// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include <float.h>
#include <new>
#include "Setting.h"

// @f4 0x14128d350
namespace ns_Inventory3DManager_UnloadModel {
enum ENUM_FORM_ID
{
};

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

    void* __vftable;
    uint64_t pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iFormFlags2;
    uint8_t cFormType;
};

class TESBoundObject;
class TESObjectREFR;

class TESBoundObject
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void UnClone3D(TESObjectREFR* apRequester);
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer();

    T* pObject;
};

class TESObjectREFR
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void SetObjectReference(TESBoundObject* apObject);

    void SetExtra(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        uint32_t uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class NiNode;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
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
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& aspObject);
};

class Main
{
public:
    static void ForceUpgradeTextures(NiAVObject* apObject, bool abForce, bool abWait);
};

class VatsEffectControl
{
public:
    static void ClearTargets();
};

struct BaseLoadedInventoryModel
{
    TESForm* pItem;
    uint64_t unk08;
    NiPointer<NiAVObject> spModel;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// stand-in for the BSTInterpolator member at +0x40
struct LocationRotationInterpStandIn
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
    LocationRotationInterpStandIn LocationRotationInterp;
    NiNode* pLightOffsetNode;
    uint64_t ItemHash;
    void* pRenderCamera;
};

struct NiPoint2 { float x, y; };
struct NiMatrix3 { float entry[3][4]; };
struct NiQuaternion { float w, x, y, z; };

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class Inventory3DManager : public BSInputEventUser
{
protected:
    void UnloadModel(LoadedInventoryModel& aLoadedModel);
    TESBoundObject* GetBoundObj(TESForm* apForm) const;

public:

    uint8_t ucFlags;
    NiPoint3 ModelPosition;
    float ModelScale;
    uint32_t unk24;
    uint64_t unk28;
    void* LoadedModelsA_pBuffer;
    uint32_t LoadedModelsA_uiCapacity;
    uint32_t unk3c;
    uint32_t LoadedModelsA_uiSize;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    void* spLoadTask;
    TESObjectREFR* pTempRef;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spOriginalExtra;
};

static_assert(offsetof(Inventory3DManager, pTempRef) == 0xb0, "layout");
static_assert(offsetof(Inventory3DManager, spOriginalExtra) == 0xb8, "layout");
static_assert(offsetof(LoadedInventoryModel, pLightOffsetNode) == 0x88, "layout");
static_assert(sizeof(LoadedInventoryModel) == 0xa0, "layout");

// src: PC_PDB_2019 0x14128d350
void Inventory3DManager::UnloadModel(LoadedInventoryModel& aLoadedModel)
{
    TESBoundObject* pObj = GetBoundObj(aLoadedModel.pItem);
    if (pObj) {
        ENUM_FORM_ID eType = aLoadedModel.pItem->GetFormType();
        if (eType == ENUM_FORM_ID(0x19) || eType == ENUM_FORM_ID(0x7b) || eType == ENUM_FORM_ID(0x15)) {
            pObj->UnClone3D(0);
        } else if (eType != ENUM_FORM_ID(0x1e)) {
            pTempRef->SetObjectReference(pObj);
            TESObjectREFR** ppRef = &pTempRef;
            (*ppRef)->SetExtra(spOriginalExtra);
            pObj->UnClone3D(pTempRef);
        }
    }
    if (pTempRef)
        VatsEffectControl::ClearTargets();
    Main::ForceUpgradeTextures(aLoadedModel.spModel, true, false);
    NiObjectGarbage::Add(NiPointer<NiRefObject>(aLoadedModel.spModel));
    aLoadedModel.spModel = 0;
    aLoadedModel.pLightOffsetNode = 0;
}
}   // namespace ns_Inventory3DManager_UnloadModel

// @f4 0x14128d460
namespace ns_Inventory3DManager_SetupItemForDisplay {
class NiNode;
class NiUpdateData;
class NiAVObject {
public:
  struct Methods {
    void *other[4];
    NiNode *(*IsNode)(NiAVObject *);
    void *slots[46];
    void *nodeSlots[7];
    void (*AttachChild)(NiNode *, NiAVObject *, bool);
    void *remaining[2];
    void (*DetachChild)(NiNode *, NiAVObject *);
  };
  Methods *methods;
  void Update(NiUpdateData &);
};
class NiNode : public NiAVObject {
public:
};

class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

class ScrapHeap;
class MemoryManager {
  friend MemoryManager &GetMemoryManager();

protected:
  static void UpdateInitState(char *apInstanceBuffer,
                              unsigned int *apuiInitFence);

public:
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

struct Entry {
  NiAVObject *key;
  NiNode *value;
  Entry *next;
};
extern Entry BSTScatterTableKernel_deadbeef_272;
extern void BSTScatterTableBase_dtor_Inventory3DManager_2(void *table);

struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  ~ScatterBase() { BSTScatterTableBase_dtor_Inventory3DManager_2(this); }
};
struct ScatterTable {
  void *pad00;
  ScatterBase table;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Closure {
  ScatterTable &objsToIgnore;
};

class TESForm;
struct LoadedInventoryModel {
  TESForm *spItemBase;
  void *pModelObj;
  NiAVObject *spModel;
  char renderState[136];
};
struct LoadedModels : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned GetSize() const { return size; }
  LoadedInventoryModel &operator[](unsigned i) const {
    return static_cast<LoadedInventoryModel *>(data)[i];
  }
  LoadedInventoryModel &back() const { return (*this)[GetSize() - 1]; }
};
class Inventory3DManager {
  char displayState[48];
  LoadedModels LoadedModelsA;

protected:
  void SetupItemForDisplay(TESForm *apItemBase);
};
struct BoundsVisitor {
  float &horizontalBoundSqr, &minZ, &maxZ;
};
extern void BSVisit_TraverseScenegraphAVObjects_lambda_c6c95ac0(NiAVObject *, Closure &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_cf545824(NiAVObject *, BoundsVisitor &);

// src: PC_PDB_2019 0x14128d460
void Inventory3DManager::SetupItemForDisplay(TESForm *apItemBase) {
  if (LoadedModelsA.size <= 0)
    return;
  NiAVObject *model = LoadedModelsA.back().spModel;
  if (model && apItemBase) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.capacity = 0;
    objsToIgnore.table.freeList = 0;
    objsToIgnore.table.freeCount = 0;
    objsToIgnore.table.sentinel = &BSTScatterTableKernel_deadbeef_272;
    objsToIgnore.table.allocator = GetMemoryManager().GetThreadScrapHeap();
    objsToIgnore.table.entries = 0;
    ScatterBase &t = objsToIgnore.table;
    if (model->methods->IsNode(model)) {
      Closure fn = {objsToIgnore};
      BSVisit_TraverseScenegraphAVObjects_lambda_c6c95ac0(model, fn);
      Entry *first = 0, *bound = 0;
      if (t.entries) {
        bound = t.entries + t.capacity;
        first = Seek(t.entries, bound);
      }
      Cursor iter;
      iter.p = first;
      iter.limit = bound;
      Entry *limit = iter.limit;
      Entry *end = t.entries ? t.entries + t.capacity : 0;
      for (; iter.p != end;) {
        iter.p->value->methods->DetachChild(iter.p->value, iter.p->key);
        do {
          ++iter.p;
        } while (IsEmpty(iter.p, limit));
      }
    }
    NiUpdateData updateData;
    model->Update(updateData);
    float horizontalBoundSqr = 0, minZ = FLT_MAX, maxZ = -FLT_MAX;
    BoundsVisitor visitor = {horizontalBoundSqr, minZ, maxZ};
    BSVisit_TraverseScenegraphGeometries_lambda_cf545824(model, visitor);
    Entry *first2 = 0, *bound2 = 0;
    if (t.entries) {
      bound2 = t.entries + t.capacity;
      first2 = Seek(t.entries, bound2);
    }
    Cursor iter2;
    iter2.p = first2;
    iter2.limit = bound2;
    Entry *limit2 = iter2.limit;
    Entry *end2 = t.entries ? t.entries + t.capacity : 0;
    for (; iter2.p != end2;) {
      iter2.p->value->methods->AttachChild(iter2.p->value, iter2.p->key, true);
      do {
        ++iter2.p;
      } while (IsEmpty(iter2.p, limit2));
    }
    model->Update(updateData);
  }
}
}   // namespace ns_Inventory3DManager_SetupItemForDisplay

// @f4 0x14128e9b0
namespace ns_nsInventory3DManager_CalcWorldBound {
class NiNode;
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
};
struct NiBound {
  NiPoint3 center;
  float radius;
  NiBound &operator=(const NiBound &o) {
    float r = o.radius;
    center = o.center;
    radius = r;
    return *this;
  }
};
class NiAVObject {
public:
  virtual void a0();
  virtual void a1();
  virtual void a2();
  virtual void a3();
  virtual NiNode *IsNode();
  virtual void a5();
  virtual void a6();
  virtual void a7();
  virtual void a8();
  virtual void a9();
  virtual void a10();
  virtual void a11();
  virtual void a12();
  virtual void a13();
  virtual void a14();
  virtual void a15();
  virtual void a16();
  virtual void a17();
  virtual void a18();
  virtual void a19();
  virtual void a20();
  virtual void a21();
  virtual void a22();
  virtual void a23();
  virtual void a24();
  virtual void a25();
  virtual void a26();
  virtual void a27();
  virtual void a28();
  virtual void a29();
  virtual void a30();
  virtual void a31();
  virtual void a32();
  virtual void a33();
  virtual void a34();
  virtual void a35();
  virtual void a36();
  virtual void a37();
  virtual void a38();
  virtual void a39();
  virtual void a40();
  virtual void a41();
  virtual void a42();
  virtual void a43();
  virtual void a44();
  virtual void a45();
  virtual void a46();
  virtual void a47();
  virtual void a48();
  virtual void a49();
  virtual void a50();
  virtual void UpdateWorldBound();

  char pad08[0xa8];
  NiBound bound;
};
class NiNode : public NiAVObject {
public:
  virtual void n52();
  virtual void n53();
  virtual void n54();
  virtual void n55();
  virtual void n56();
  virtual void n57();
  virtual void AttachChild(NiAVObject *child, bool first);
  virtual void n59();
  virtual void n60();
  virtual void DetachChild(NiAVObject *child);
};

struct NiUpdateData {
  float time;
  void *a;
  void *b;
  unsigned flags;
  NiUpdateData() : time(0), a(0), b(0), flags(0) {}
};

class ScrapHeap;
class MemoryManager {
public:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

struct Entry {
  NiAVObject *key;
  NiNode *value;
  Entry *next;
};
extern Entry BSTScatterTableKernel_deadbeef_272;
extern void BSTScatterTableBase_dtor_Inventory3DManager_2(void *table);
void ProcessForwardableRequest(void *, void *);

struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  ~ScatterBase() { BSTScatterTableBase_dtor_Inventory3DManager_2(this); }
};
struct ScatterTable {
  void *pad00;
  ScatterBase table;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Closure {
  ScatterTable &objsToIgnore;
};
extern void BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f(NiAVObject *apObject, Closure &arFunc);

// src: PC_PDB_2019 0x14128e9b0
namespace nsInventory3DManager {
void CalcWorldBound(NiAVObject *apObject, NiBound &arBound) {
  if (!apObject)
    return;
  if (apObject->IsNode()) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.sentinel = &BSTScatterTableKernel_deadbeef_272;
    objsToIgnore.table.capacity = 0;
    objsToIgnore.table.freeList = 0;
    objsToIgnore.table.freeCount = 0;
    objsToIgnore.table.allocator = GetMemoryManager().GetThreadScrapHeap();
    objsToIgnore.table.entries = 0;
    Closure fn = {objsToIgnore};
    BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f(apObject, fn);
    ScatterBase &t = objsToIgnore.table;
    if (t.capacity != t.freeList) {
      Entry *first = 0, *bound = 0;
      if (t.entries) {
        bound = t.entries + t.capacity;
        first = Seek(t.entries, bound);
      }
      Cursor iter;
      iter.p = first;
      iter.limit = bound;
      Entry *limit = iter.limit;
      Entry *end = t.entries ? t.entries + t.capacity : 0;
      for (; iter.p != end;) {
        iter.p->value->DetachChild(iter.p->key);
        do {
          ++iter.p;
        } while (IsEmpty(iter.p, limit));
      }
      NiUpdateData data;
      ProcessForwardableRequest(apObject, &data);
      apObject->UpdateWorldBound();
      arBound = apObject->bound;
      Entry *first2 = 0, *bound2 = 0;
      if (t.entries) {
        bound2 = t.entries + t.capacity;
        first2 = Seek(t.entries, bound2);
      }
      Cursor iter2;
      iter2.p = first2;
      iter2.limit = bound2;
      Entry *limit2 = iter2.limit;
      Entry *end2 = t.entries ? t.entries + t.capacity : 0;
      for (; iter2.p != end2;) {
        iter2.p->value->AttachChild(iter2.p->key, true);
        do {
          ++iter2.p;
        } while (IsEmpty(iter2.p, limit2));
      }
      ProcessForwardableRequest(apObject, &data);
    } else {
      arBound = apObject->bound;
    }
  } else {
    arBound = apObject->bound;
  }
}
}
}   // namespace ns_nsInventory3DManager_CalcWorldBound

// @f4 0x1412906b0
namespace ns_BSTArray_Add_Inventory3DManager {
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
struct RefPtr {
    RefPtr(const RefPtr& other) {
        NiRefObject* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }
    ~RefPtr() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;
};

struct EffectArray;
void BSTArray_ConstructItems_Inventory3DManager(EffectArray* array, uint32_t index, uint32_t count, void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

struct EffectArray {
    uint32_t BSTArray_Add_Inventory3DManager(void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a 0xa0-byte effect entry and initialises it; returns its index or -1.
uint32_t EffectArray::BSTArray_Add_Inventory3DManager(void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, 0xa0);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems_Inventory3DManager(this, index, 1, first, second, pointer, strength, third, fourth);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Inventory3DManager

// @f4 0x141293780
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_Inventory3DManager {
class BSShaderData;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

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
typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_16;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_16;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x141293780
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry::~HandleEntry() {}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_Inventory3DManager

// @f4 0x1412937e0
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_Inventory3DManager_2 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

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
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_23;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_23;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x1412937e0
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry::~HandleEntry() {}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_Inventory3DManager_2

// @f4 0x1412943a0
namespace ns_BSQueuedResourceCollection_Add_Inventory3DManager {
class BSShaderData;
class BSFixedString {
public:
    const char* data;
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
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
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_16;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_16;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<24> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x1412943a0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace ns_BSQueuedResourceCollection_Add_Inventory3DManager

// @f4 0x1412944a0
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSTextureDB_DBTraits_1_Add {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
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
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_23;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_23;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<24> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x1412944a0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSTextureDB_DBTraits_1_Add

// @f4 0x1412946e0
namespace ns_BSTArray_Add_Inventory3DManager_3 {
// src: PDB 1.10.155

extern "C" void BSFixedString_ctor_BSFixedString_2(void* dst, void* src);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct MoveHandle {
    void* p;
    __forceinline MoveHandle(MoveHandle&& o) : p(o.p) { o.p = 0; }
};

struct BSFixedStringMove {
    const char* s;
    __forceinline BSFixedStringMove(BSFixedStringMove&& o) { BSFixedString_ctor_BSFixedString_2(this, &o); }
};

namespace BSTextureDB { struct DBTraits {}; }
namespace BSResource { template <class T> class EntryDB {}; }

template <class DB, int N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        MoveHandle pHandle;
        BSFixedStringMove name;
        uint32_t flags;
        __forceinline HandleEntry(HandleEntry&& o)
            : pHandle(static_cast<MoveHandle&&>(o.pHandle)),
              name(static_cast<BSFixedStringMove&&>(o.name)),
              flags(o.flags) {
            o.flags = 0xffffffffu;
        }
    };
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;
    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() { return (capacity & 0x80000000u) ? static_cast<void*>(storage.local) : storage.heap; }
};

struct LocalFunctor {
    void* vftable;
    BSTSmallArrayHeapAllocator<24>* allocator;
    __forceinline LocalFunctor(BSTSmallArrayHeapAllocator<24>* a) : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
};

template <>
uint32_t BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Add(
    BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry&& item) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), GetCapacity(), sizeof(BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry));
    }
    ::new (static_cast<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry*>(GetData()) + idx)
        BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry(
            static_cast<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry&&>(item));
    return idx;
}
}   // namespace ns_BSTArray_Add_Inventory3DManager_3

// @f4 0x1412947a0
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_AddTexture {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString constructors and destructor)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    BSFixedString(BSFixedString&& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A texture name and whether it is sRGB.  src: PC_PDB_2019 (BSTTuple<BSFixedString,bool>)
struct Unknown_Texture {
    Unknown_Texture(const BSFixedString& name, bool sRGB) : first(name), second(sRGB) {}
    Unknown_Texture(Unknown_Texture&& other)
        : first(static_cast<BSFixedString&&>(other.first)), second(other.second)
    {
    }

    BSFixedString first;
    bool second;
};

// A BSTArray<BSTTuple<BSFixedString,bool>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (TexturesToLoadA)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(Unknown_Texture&& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Texture));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<Unknown_Texture*>(data) + index) Unknown_Texture(static_cast<Unknown_Texture&&>(item));
        return index;
    }
};

// A BSTSmallArray of one resource handle entry.  src: PC_PDB_2019 (HandlesA)
struct Unknown_Handles {
    uint32_t capacityAndFlag;
    void* data;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t size;
};

namespace nsInventory3DManager {

// A queued load of the textures of a material swap.  src: PC_PDB_2019 0x1412947a0 (class layout)
class NewInventoryMenuItemMaterialSwapTextureLoadTask {
public:
    void AddTexture(const char* apTextureName, bool asRGB);

    // BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1> (QueuedFile at 0x00)
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
    // BSResource::IEntryDB::PostFlushNotify at 0x60
    void* postFlushVtable;
    uint32_t State;
    void* pNext;
    uint32_t uiBusyCount;
    uint32_t ePreviousPriority;
    bool bWarnOnError;
    Unknown_Handles HandlesA;
    uint32_t BusyList;
    Unknown_Array TexturesToLoadA;
    void* spMaterialTask;
};

// src: PC_PDB_2019 0x1412947a0
void NewInventoryMenuItemMaterialSwapTextureLoadTask::AddTexture(const char* apTextureName, bool asRGB)
{
    TexturesToLoadA.Add(Unknown_Texture(BSFixedString(apTextureName), asRGB));
}

}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_AddTexture

// @f4 0x141294ab0
namespace ns_BSTArray_Clear_Inventory3DManager {
class BSShaderData;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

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
typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_16;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_16;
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
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x141294ab0
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<24> >::Clear(bool abDeallocate) {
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
}   // namespace ns_BSTArray_Clear_Inventory3DManager

// @f4 0x141294b80
namespace ns_BSTArray_Clear_Inventory3DManager_2 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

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
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_23;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_23;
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
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x141294b80
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<24> >::Clear(bool abDeallocate) {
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
}   // namespace ns_BSTArray_Clear_Inventory3DManager_2

// @f4 0x141294da0
namespace ns_BSTArray_DestructItems_Inventory3DManager {
namespace BSMaterialDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_BGSModelMaterialSwap(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x100700];
    struct {
        ReleaseQueue Buckets[32];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            BSResource_EntryQueue_Push_BGSModelMaterialSwap(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* BSTSingletonSDMBase_pinstanceS_16;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = BSTSingletonSDMBase_pinstanceS_16;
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

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry MaterialHandleEntry;

template <>
// src: PC_PDB_2019 0x141294da0
void BSTArray<MaterialHandleEntry, BSTSmallArrayHeapAllocator<24> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    MaterialHandleEntry* items = static_cast<MaterialHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    MaterialHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~MaterialHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_Inventory3DManager

// @f4 0x141294e40
namespace ns_BSTArray_DestructItems_Inventory3DManager_2 {
namespace BSTextureDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct TextureReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_ModelLoader_5(TextureReleaseQueue* queue, BSResource::EntryBase* entry);
struct TextureReleaseState {
    unsigned char precedingState[0x22700];
    struct {
        TextureReleaseQueue Buckets[64];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 63;
            BSResource_EntryQueue_Push_ModelLoader_5(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern TextureReleaseState* BSTSingletonSDMBase_pinstanceS_23;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection;

template <unsigned int Count>
class BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, Count> {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    TextureReleaseState* state = BSTSingletonSDMBase_pinstanceS_23;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 63);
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

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry TextureHandleEntry;

template <>
// src: PC_PDB_2019 0x141294e40
void BSTArray<TextureHandleEntry, BSTSmallArrayHeapAllocator<24> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    TextureHandleEntry* items = static_cast<TextureHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    TextureHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~TextureHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_Inventory3DManager_2

// @f4 0x141294ee0
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems {
class TESForm {
public:
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
class TESBoundObject : public TESForm {};
class AlchemyItem : public TESBoundObject {};
class BGSCreatedObjectManager {
public:
    class BSTCreatedObjectSmartPointerPolicy;
};
extern BGSCreatedObjectManager* BSTSingletonSDMBase_pinstanceS_21;
extern bool TESForm_IsCreated(const TESForm*);
extern void BGSCreatedObjectManager_DecrementRef(BGSCreatedObjectManager*, AlchemyItem*);

template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* form = pPtr;
        if (form && TESForm_IsCreated(form) && form->cFormType == 0x30)
            BGSCreatedObjectManager_DecrementRef(BSTSingletonSDMBase_pinstanceS_21, static_cast<AlchemyItem*>(form));
    }
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;

    void DecRefCount() {
        const long newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};
template<class T> class NiPointer {
    T* ptr;
public:
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
};

struct BaseLoadedInventoryModel {
    BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;
    TESBoundObject* pModelObj;
    NiPointer<NiAVObject> spModel;
    float PanMinima[2], PanMaxima[2];
    float fInitialDistance, fBoundRadius, HorizontalBound, VerticalBound, VerticalBoundOffset;
    ~BaseLoadedInventoryModel() {
        if (pModelObj && pModelObj->TestFlag(14))
            delete pModelObj;
    }
};

class NiNode;
class NiCamera;
struct LoadedInventoryModel : BaseLoadedInventoryModel {
    unsigned char LocationRotationInterp[72];
    NiNode* pLightOffsetNode;
    unsigned __int64 ItemHash;
    NiCamera* pRenderCamera;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141294ee0
void BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    LoadedInventoryModel* first = static_cast<LoadedInventoryModel*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++first)
        first->~LoadedInventoryModel();
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems

// @f4 0x142ac9f40
namespace ns_init_bShowInventory3D {
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
}   // namespace ns_init_bShowInventory3D

// @f4 0x142ac9fc0
namespace ns_init_fInventory3DBoundRadiusMult {
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
}   // namespace ns_init_fInventory3DBoundRadiusMult

// @f4 0x142aca030
namespace ns_init_fInventory3DBoundRadiusScale {
// src: PC_PDB_2019 0x142aca030: fInventory3DBoundRadiusScale. One definition, two functions: its dynamic initializer 0x142aca030 and its atexit
// destructor 0x142bf26d0.
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);
}   // namespace ns_init_fInventory3DBoundRadiusScale

// @f4 0x142aca0a0
namespace ns_init_fInventory3DItemPosX {
// src: PC_PDB_2019 0x142aca0a0: fInventory3DItemPosX. One definition, two functions: its dynamic initializer 0x142aca0a0 and its atexit
// destructor 0x142bf2710.
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);
}   // namespace ns_init_fInventory3DItemPosX

// @f4 0x142aca650
namespace ns_init_fInventory3DItemScreenPosY {
// src: PC_PDB_2019 0x142aca650: fInventory3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142aca650 and its atexit
// destructor 0x142bf2a50.
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);
}   // namespace ns_init_fInventory3DItemScreenPosY

// @f4 0x142aca6c0
namespace ns_init_fInventory3DItemZoomScale {
// src: PC_PDB_2019 0x142aca6c0: fInventory3DItemZoomScale. One definition, two functions: its dynamic initializer 0x142aca6c0 and its atexit
// destructor 0x142bf2a90.
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);
}   // namespace ns_init_fInventory3DItemZoomScale

// @f4 0x142aca730
namespace ns_init_fInventory3DItemZoomSpeed {
// src: PC_PDB_2019 0x142aca730: fInventory3DItemZoomSpeed. One definition, two functions: its dynamic initializer 0x142aca730 and its atexit
// destructor 0x142bf2ad0.
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);
}   // namespace ns_init_fInventory3DItemZoomSpeed

// @f4 0x142bf2650
namespace ns_atexit_bShowInventory3D {
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
}   // namespace ns_atexit_bShowInventory3D

// @f4 0x142bf2690
namespace ns_atexit_fInventory3DBoundRadiusMult {
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
}   // namespace ns_atexit_fInventory3DBoundRadiusMult

// @f4 0x142bf26d0
namespace ns_atexit_fInventory3DBoundRadiusScale {
// src: PC_PDB_2019 0x142aca030: fInventory3DBoundRadiusScale. One definition, two functions: its dynamic initializer 0x142aca030 and its atexit
// destructor 0x142bf26d0.
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);
}   // namespace ns_atexit_fInventory3DBoundRadiusScale

// @f4 0x142bf2710
namespace ns_atexit_fInventory3DItemPosX {
// src: PC_PDB_2019 0x142aca0a0: fInventory3DItemPosX. One definition, two functions: its dynamic initializer 0x142aca0a0 and its atexit
// destructor 0x142bf2710.
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);
}   // namespace ns_atexit_fInventory3DItemPosX

// @f4 0x142bf2750
namespace ns_atexit_fInventory3DItemPosXWide {
// src: PC_PDB_2019 0x142aca110: fInventory3DItemPosXWide. One definition, two functions: its dynamic initializer 0x142aca110 and its atexit
// destructor 0x142bf2750.
SettingT<INISettingCollection> fInventory3DItemPosXWide("fInventory3DItemPosXWide:Interface", 0.0f);
}   // namespace ns_atexit_fInventory3DItemPosXWide

// @f4 0x142bf2790
namespace ns_atexit_fInventory3DItemPosY {
// src: PC_PDB_2019 0x142aca180: fInventory3DItemPosY. One definition, two functions: its dynamic initializer 0x142aca180 and its atexit
// destructor 0x142bf2790.
SettingT<INISettingCollection> fInventory3DItemPosY("fInventory3DItemPosY:Interface", 120.0f);
}   // namespace ns_atexit_fInventory3DItemPosY

// @f4 0x142bf27d0
namespace ns_atexit_fInventory3DItemPosYOffset {
// src: PC_PDB_2019 0x142aca1f0: fInventory3DItemPosYOffset. One definition, two functions: its dynamic initializer 0x142aca1f0 and its atexit
// destructor 0x142bf27d0.
SettingT<INISettingCollection> fInventory3DItemPosYOffset("fInventory3DItemPosYOffset:Interface", -40.0f);
}   // namespace ns_atexit_fInventory3DItemPosYOffset

// @f4 0x142bf2810
namespace ns_atexit_fInventory3DItemPosYWide {
// src: PC_PDB_2019 0x142aca260: fInventory3DItemPosYWide. One definition, two functions: its dynamic initializer 0x142aca260 and its atexit
// destructor 0x142bf2810.
SettingT<INISettingCollection> fInventory3DItemPosYWide("fInventory3DItemPosYWide:Interface", 45.0f);
}   // namespace ns_atexit_fInventory3DItemPosYWide

// @f4 0x142bf2850
namespace ns_atexit_fInventory3DItemPosZ {
// src: PC_PDB_2019 0x142aca2d0: fInventory3DItemPosZ. One definition, two functions: its dynamic initializer 0x142aca2d0 and its atexit
// destructor 0x142bf2850.
SettingT<INISettingCollection> fInventory3DItemPosZ("fInventory3DItemPosZ:Interface", 0.0f);
}   // namespace ns_atexit_fInventory3DItemPosZ

// @f4 0x142bf2890
namespace ns_atexit_fInventory3DItemPosZOffset {
// src: PC_PDB_2019 0x142aca340: fInventory3DItemPosZOffset. One definition, two functions: its dynamic initializer 0x142aca340 and its atexit
// destructor 0x142bf2890.
SettingT<INISettingCollection> fInventory3DItemPosZOffset("fInventory3DItemPosZOffset:Interface", 40.0f);
}   // namespace ns_atexit_fInventory3DItemPosZOffset

// @f4 0x142bf28d0
namespace ns_atexit_fInventory3DItemPosZWide {
// src: PC_PDB_2019 0x142aca3b0: fInventory3DItemPosZWide. One definition, two functions: its dynamic initializer 0x142aca3b0 and its atexit
// destructor 0x142bf28d0.
SettingT<INISettingCollection> fInventory3DItemPosZWide("fInventory3DItemPosZWide:Interface", 0.0f);
}   // namespace ns_atexit_fInventory3DItemPosZWide

// @f4 0x142bf2910
namespace ns_atexit_fInventory3DItemRotMouseSpeed {
// src: PC_PDB_2019 0x142aca420: fInventory3DItemRotMouseSpeed. One definition, two functions: its dynamic initializer 0x142aca420 and its atexit
// destructor 0x142bf2910.
SettingT<INISettingCollection> fInventory3DItemRotMouseSpeed("fInventory3DItemRotMouseSpeed:Interface", 5.0f);
}   // namespace ns_atexit_fInventory3DItemRotMouseSpeed

// @f4 0x142bf2950
namespace ns_atexit_fInventory3DItemRotSpeed {
// src: PC_PDB_2019 0x142aca490: fInventory3DItemRotSpeed. One definition, two functions: its dynamic initializer 0x142aca490 and its atexit
// destructor 0x142bf2950.
SettingT<INISettingCollection> fInventory3DItemRotSpeed("fInventory3DItemRotSpeed:Interface", 1.5f);
}   // namespace ns_atexit_fInventory3DItemRotSpeed

// @f4 0x142bf2990
namespace ns_atexit_fInventory3DItemScale {
// src: PC_PDB_2019 0x142aca500: fInventory3DItemScale. One definition, two functions: its dynamic initializer 0x142aca500 and its atexit
// destructor 0x142bf2990.
SettingT<INISettingCollection> fInventory3DItemScale("fInventory3DItemPosScale:Interface", 1.87f);
}   // namespace ns_atexit_fInventory3DItemScale

// @f4 0x142bf29d0
namespace ns_atexit_fInventory3DItemScaleWide {
// src: PC_PDB_2019 0x142aca570: fInventory3DItemScaleWide. One definition, two functions: its dynamic initializer 0x142aca570 and its atexit
// destructor 0x142bf29d0.
SettingT<INISettingCollection> fInventory3DItemScaleWide("fInventory3DItemPosScaleWide:Interface", 1.5f);
}   // namespace ns_atexit_fInventory3DItemScaleWide

// @f4 0x142bf2a10
namespace ns_atexit_fInventory3DItemScreenPosX {
// src: PC_PDB_2019 0x142aca5e0: fInventory3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142aca5e0 and its atexit
// destructor 0x142bf2a10.
SettingT<INISettingCollection> fInventory3DItemScreenPosX("fInventory3DItemScreenPosX:Interface", 0.5f);
}   // namespace ns_atexit_fInventory3DItemScreenPosX

// @f4 0x142bf2a50
namespace ns_atexit_fInventory3DItemScreenPosY {
// src: PC_PDB_2019 0x142aca650: fInventory3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142aca650 and its atexit
// destructor 0x142bf2a50.
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);
}   // namespace ns_atexit_fInventory3DItemScreenPosY

// @f4 0x142bf2a90
namespace ns_atexit_fInventory3DItemZoomScale {
// src: PC_PDB_2019 0x142aca6c0: fInventory3DItemZoomScale. One definition, two functions: its dynamic initializer 0x142aca6c0 and its atexit
// destructor 0x142bf2a90.
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);
}   // namespace ns_atexit_fInventory3DItemZoomScale

// @f4 0x142bf2ad0
namespace ns_atexit_fInventory3DItemZoomSpeed {
// src: PC_PDB_2019 0x142aca730: fInventory3DItemZoomSpeed. One definition, two functions: its dynamic initializer 0x142aca730 and its atexit
// destructor 0x142bf2ad0.
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);
}   // namespace ns_atexit_fInventory3DItemZoomSpeed

// @f4 0x142bf2b10
namespace ns_atexit_fInventory3DItemZoomX {
// src: PC_PDB_2019 0x142aca7a0: fInventory3DItemZoomX. One definition, two functions: its dynamic initializer 0x142aca7a0 and its atexit
// destructor 0x142bf2b10.
SettingT<INISettingCollection> fInventory3DItemZoomX("fInventory3DItemZoomX:Interface", 0.0f);
}   // namespace ns_atexit_fInventory3DItemZoomX

// @f4 0x142bf2b50
namespace ns_atexit_fInventory3DItemZoomY {
// src: PC_PDB_2019 0x142aca810: fInventory3DItemZoomY. One definition, two functions: its dynamic initializer 0x142aca810 and its atexit
// destructor 0x142bf2b50.
SettingT<INISettingCollection> fInventory3DItemZoomY("fInventory3DItemZoomY:Interface", -500.0f);
}   // namespace ns_atexit_fInventory3DItemZoomY

// @f4 0x142bf2b90
namespace ns_atexit_fInventory3DItemZoomZ {
// src: PC_PDB_2019 0x142aca880: fInventory3DItemZoomZ. One definition, two functions: its dynamic initializer 0x142aca880 and its atexit
// destructor 0x142bf2b90.
SettingT<INISettingCollection> fInventory3DItemZoomZ("fInventory3DItemZoomZ:Interface", 0.0f);
}   // namespace ns_atexit_fInventory3DItemZoomZ

// @f4 0x142bf2bd0
namespace ns_atexit_fInventory3DMaxScreenThreshold {
// src: PC_PDB_2019 0x142aca8f0: fInventory3DMaxScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca8f0 and its atexit
// destructor 0x142bf2bd0.
SettingT<INISettingCollection> fInventory3DMaxScreenThreshold("fInventory3DMaxScreenThreshold:Interface", 0.7f);
}   // namespace ns_atexit_fInventory3DMaxScreenThreshold

// @f4 0x142bf2c10
namespace ns_atexit_fInventory3DMinScreenThreshold {
// src: PC_PDB_2019 0x142aca960: fInventory3DMinScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca960 and its atexit
// destructor 0x142bf2c10.
SettingT<INISettingCollection> fInventory3DMinScreenThreshold("fInventory3DMinScreenThreshold:Interface", 0.25f);
}   // namespace ns_atexit_fInventory3DMinScreenThreshold

// @f4 0x142bf2c50
namespace ns_atexit_fInventory3DTransitionTime {
// src: PC_PDB_2019 0x142aca9d0: fInventory3DTransitionTime. One definition, two functions: its dynamic initializer 0x142aca9d0 and its atexit
// destructor 0x142bf2c50.
SettingT<INISettingCollection> fInventory3DTransitionTime("fInventory3DTransitionTime:Interface", 0.0f);
}   // namespace ns_atexit_fInventory3DTransitionTime

// @f4 0x142bf2c90
namespace ns_atexit_fInventoryLight2DiffuseColorB {
// src: PC_PDB_2019 0x142acaa40: fInventoryLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaa40 and its atexit
// destructor 0x142bf2c90.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorB("fInventoryLight2DiffuseColorB:Interface", 1.0f);
}   // namespace ns_atexit_fInventoryLight2DiffuseColorB

// @f4 0x142bf2cd0
namespace ns_atexit_fInventoryLight2DiffuseColorG {
// src: PC_PDB_2019 0x142acaab0: fInventoryLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaab0 and its atexit
// destructor 0x142bf2cd0.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorG("fInventoryLight2DiffuseColorG:Interface", 1.0f);
}   // namespace ns_atexit_fInventoryLight2DiffuseColorG

// @f4 0x142bf2d10
namespace ns_atexit_fInventoryLight2DiffuseColorR {
// src: PC_PDB_2019 0x142acab20: fInventoryLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acab20 and its atexit
// destructor 0x142bf2d10.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorR("fInventoryLight2DiffuseColorR:Interface", 1.0f);
}   // namespace ns_atexit_fInventoryLight2DiffuseColorR

// @f4 0x142bf2d50
namespace ns_atexit_fInventoryLight2DimmerValue {
// src: PC_PDB_2019 0x142acab90: fInventoryLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acab90 and its atexit
// destructor 0x142bf2d50.
SettingT<INISettingCollection> fInventoryLight2DimmerValue("fInventoryLight2DimmerValue:Interface", 2.25f);
}   // namespace ns_atexit_fInventoryLight2DimmerValue

// @f4 0x142bf2d90
namespace ns_atexit_fInventoryLight2Radius {
// src: PC_PDB_2019 0x142acac00: fInventoryLight2Radius. One definition, two functions: its dynamic initializer 0x142acac00 and its atexit
// destructor 0x142bf2d90.
SettingT<INISettingCollection> fInventoryLight2Radius("fInventoryLight2Radius:Interface", 2000.0f);
}   // namespace ns_atexit_fInventoryLight2Radius

// @f4 0x142bf2dd0
namespace ns_atexit_fInventoryLight3DiffuseColorB {
// src: PC_PDB_2019 0x142acac70: fInventoryLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acac70 and its atexit
// destructor 0x142bf2dd0.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorB("fInventoryLight3DiffuseColorB:Interface", 0.63f);
}   // namespace ns_atexit_fInventoryLight3DiffuseColorB

// @f4 0x142bf2e10
namespace ns_atexit_fInventoryLight3DiffuseColorG {
// src: PC_PDB_2019 0x142acace0: fInventoryLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acace0 and its atexit
// destructor 0x142bf2e10.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorG("fInventoryLight3DiffuseColorG:Interface", 0.67f);
}   // namespace ns_atexit_fInventoryLight3DiffuseColorG

// @f4 0x142bf2e50
namespace ns_atexit_fInventoryLight3DiffuseColorR {
// src: PC_PDB_2019 0x142acad50: fInventoryLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acad50 and its atexit
// destructor 0x142bf2e50.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorR("fInventoryLight3DiffuseColorR:Interface", 0.71f);
}   // namespace ns_atexit_fInventoryLight3DiffuseColorR

// @f4 0x142bf2e90
namespace ns_atexit_fInventoryLight3DimmerValue {
// src: PC_PDB_2019 0x142acadc0: fInventoryLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acadc0 and its atexit
// destructor 0x142bf2e90.
SettingT<INISettingCollection> fInventoryLight3DimmerValue("fInventoryLight3DimmerValue:Interface", 2.5f);
}   // namespace ns_atexit_fInventoryLight3DimmerValue

// @f4 0x142bf2ed0
namespace ns_atexit_fInventoryLight3Radius {
// src: PC_PDB_2019 0x142acae30: fInventoryLight3Radius. One definition, two functions: its dynamic initializer 0x142acae30 and its atexit
// destructor 0x142bf2ed0.
SettingT<INISettingCollection> fInventoryLight3Radius("fInventoryLight3Radius:Interface", 1800.0f);
}   // namespace ns_atexit_fInventoryLight3Radius

// @f4 0x142bf2f10
namespace ns_atexit_fInventoryLightDiffuseColorB {
// src: PC_PDB_2019 0x142acaea0: fInventoryLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaea0 and its atexit
// destructor 0x142bf2f10.
SettingT<INISettingCollection> fInventoryLightDiffuseColorB("fInventoryLightDiffuseColorB:Interface", 0.785f);
}   // namespace ns_atexit_fInventoryLightDiffuseColorB

// @f4 0x142bf2f50
namespace ns_atexit_fInventoryLightDiffuseColorG {
// src: PC_PDB_2019 0x142acaf10: fInventoryLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaf10 and its atexit
// destructor 0x142bf2f50.
SettingT<INISettingCollection> fInventoryLightDiffuseColorG("fInventoryLightDiffuseColorG:Interface", 0.758f);
}   // namespace ns_atexit_fInventoryLightDiffuseColorG

// @f4 0x142bf2f90
namespace ns_atexit_fInventoryLightDiffuseColorR {
// src: PC_PDB_2019 0x142acaf80: fInventoryLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acaf80 and its atexit
// destructor 0x142bf2f90.
SettingT<INISettingCollection> fInventoryLightDiffuseColorR("fInventoryLightDiffuseColorR:Interface", 0.641f);
}   // namespace ns_atexit_fInventoryLightDiffuseColorR

// @f4 0x142bf2fd0
namespace ns_atexit_fInventoryLightDimmerValue {
// src: PC_PDB_2019 0x142acaff0: fInventoryLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acaff0 and its atexit
// destructor 0x142bf2fd0.
SettingT<INISettingCollection> fInventoryLightDimmerValue("fInventoryLightDimmerValue:Interface", 7.0f);
}   // namespace ns_atexit_fInventoryLightDimmerValue

// @f4 0x142bf3010
namespace ns_atexit_fInventoryLightRadius {
// src: PC_PDB_2019 0x142acb060: fInventoryLightRadius. One definition, two functions: its dynamic initializer 0x142acb060 and its atexit
// destructor 0x142bf3010.
SettingT<INISettingCollection> fInventoryLightRadius("fInventoryLightRadius:Interface", 2400.0f);
}   // namespace ns_atexit_fInventoryLightRadius

// @f4 0x142bf3050
namespace ns_atexit_fInventoryMenuLight2X {
// src: PC_PDB_2019 0x142acb0d0: fInventoryMenuLight2X. One definition, two functions: its dynamic initializer 0x142acb0d0 and its atexit
// destructor 0x142bf3050.
SettingT<INISettingCollection> fInventoryMenuLight2X("fInventoryMenuLight2X:Interface", 500.0f);
}   // namespace ns_atexit_fInventoryMenuLight2X

// @f4 0x142bf3090
namespace ns_atexit_fInventoryMenuLight2Y {
// src: PC_PDB_2019 0x142acb140: fInventoryMenuLight2Y. One definition, two functions: its dynamic initializer 0x142acb140 and its atexit
// destructor 0x142bf3090.
SettingT<INISettingCollection> fInventoryMenuLight2Y("fInventoryMenuLight2Y:Interface", -250.0f);
}   // namespace ns_atexit_fInventoryMenuLight2Y

// @f4 0x142bf30d0
namespace ns_atexit_fInventoryMenuLight2Z {
// src: PC_PDB_2019 0x142acb1b0: fInventoryMenuLight2Z. One definition, two functions: its dynamic initializer 0x142acb1b0 and its atexit
// destructor 0x142bf30d0.
SettingT<INISettingCollection> fInventoryMenuLight2Z("fInventoryMenuLight2Z:Interface", 400.0f);
}   // namespace ns_atexit_fInventoryMenuLight2Z

// @f4 0x142bf3110
namespace ns_atexit_fInventoryMenuLight3X {
// src: PC_PDB_2019 0x142acb220: fInventoryMenuLight3X. One definition, two functions: its dynamic initializer 0x142acb220 and its atexit
// destructor 0x142bf3110.
SettingT<INISettingCollection> fInventoryMenuLight3X("fInventoryMenuLight3X:Interface", -650.0f);
}   // namespace ns_atexit_fInventoryMenuLight3X

// @f4 0x142bf3150
namespace ns_atexit_fInventoryMenuLight3Y {
// src: PC_PDB_2019 0x142acb290: fInventoryMenuLight3Y. One definition, two functions: its dynamic initializer 0x142acb290 and its atexit
// destructor 0x142bf3150.
SettingT<INISettingCollection> fInventoryMenuLight3Y("fInventoryMenuLight3Y:Interface", -512.0f);
}   // namespace ns_atexit_fInventoryMenuLight3Y

// @f4 0x142bf3190
namespace ns_atexit_fInventoryMenuLight3Z {
// src: PC_PDB_2019 0x142acb300: fInventoryMenuLight3Z. One definition, two functions: its dynamic initializer 0x142acb300 and its atexit
// destructor 0x142bf3190.
SettingT<INISettingCollection> fInventoryMenuLight3Z("fInventoryMenuLight3Z:Interface", -300.0f);
}   // namespace ns_atexit_fInventoryMenuLight3Z

// @f4 0x142bf31d0
namespace ns_atexit_fInventoryMenuLightX {
// src: PC_PDB_2019 0x142acb370: fInventoryMenuLightX. One definition, two functions: its dynamic initializer 0x142acb370 and its atexit
// destructor 0x142bf31d0.
SettingT<INISettingCollection> fInventoryMenuLightX("fInventoryMenuLightX:Interface", -300.0f);
}   // namespace ns_atexit_fInventoryMenuLightX

// @f4 0x142bf3210
namespace ns_atexit_fInventoryMenuLightY {
// src: PC_PDB_2019 0x142acb3e0: fInventoryMenuLightY. One definition, two functions: its dynamic initializer 0x142acb3e0 and its atexit
// destructor 0x142bf3210.
SettingT<INISettingCollection> fInventoryMenuLightY("fInventoryMenuLightY:Interface", 600.0f);
}   // namespace ns_atexit_fInventoryMenuLightY

// @f4 0x142bf3250
namespace ns_atexit_fInventoryMenuLightZ {
// src: PC_PDB_2019 0x142acb450: fInventoryMenuLightZ. One definition, two functions: its dynamic initializer 0x142acb450 and its atexit
// destructor 0x142bf3250.
SettingT<INISettingCollection> fInventoryMenuLightZ("fInventoryMenuLightZ:Interface", 460.0f);
}   // namespace ns_atexit_fInventoryMenuLightZ

// @f4 0x142bf3290
namespace ns_atexit_fModOffset {
// src: PC_PDB_2019 0x142acb4e0: fModOffset. One definition, two functions: its dynamic initializer 0x142acb4e0 and its atexit
// destructor 0x142bf3290.
SettingT<INISettingCollection> fModOffset("fModOffset:Interface", 5.0f);
}   // namespace ns_atexit_fModOffset

// @f4 0x142bf32d0
namespace ns_atexit_fModZoom {
// src: PC_PDB_2019 0x142acb550: fModZoom. One definition, two functions: its dynamic initializer 0x142acb550 and its atexit
// destructor 0x142bf32d0.
SettingT<INISettingCollection> fModZoom("fModZoom:Interface", 0.8f);
}   // namespace ns_atexit_fModZoom
