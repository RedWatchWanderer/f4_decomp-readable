// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "ENUM_FORM_ID.h"
#include <stdio.h>
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "NiTransform.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x1403ac3c0
namespace ns_CELLJobs_BuildParticleUpdateJobList {
// addr: 0x1403ac3c0
// src: public symbol, PC_PDB_2019 0x1403ac3c0

struct ScopedMemoryContext { uint32_t uiPrevious; ScopedMemoryContext(uint32_t auiContext) throw() : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; } ~ScopedMemoryContext() throw() { etMemContextS_2 = uiPrevious; } };

extern SettingT<INIPrefSettingCollection> iMaxDesiredParticles;

class JobList {
public:
    void BSJobs_JobList_AddJob(void (*apFunction)(void*), void* apData, const char* apName);

    void* pJob;
};

class ParticleOwner {
public:
    void* pUnknown000[37];
    void** ppEntries;
    unsigned short usMaxSize;
    unsigned short usSize;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

extern NiPointer<ParticleOwner> BSParticleSystemManager_spInstance;

void NiParticles_UpdateGlobalEmissionScale(unsigned int auiMaxDesiredParticles);
void CELLJobs_RunMPS(void* apData);

void CELLJobs_BuildParticleUpdateJobList(JobList* apJobList) {
    ScopedMemoryContext kContext(0x67);
    NiParticles_UpdateGlobalEmissionScale(iMaxDesiredParticles.uValue.u);
    const unsigned int uiCount = BSParticleSystemManager_spInstance->usSize;
    for (unsigned int i = 0; i < uiCount; ++i) {
        if (BSParticleSystemManager_spInstance->ppEntries[i]) {
            apJobList->BSJobs_JobList_AddJob(CELLJobs_RunMPS, reinterpret_cast<void*>(static_cast<uintptr_t>(i)), nullptr);
        }
    }
}
}   // namespace ns_CELLJobs_BuildParticleUpdateJobList

// @f4 0x1403ac500
namespace ns_CELLJobs_Queue3D {
class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle {};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

namespace BSJobs
{
class JobList
{
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
};
}

class NiAVObject
{
public:
    uint8_t unk000[0x108];
    uint64_t m_uFlags;   // 108
    bool GetBit3() const { return ((m_uFlags >> 3) & 1) != 0; }
};

struct RunAnimationsParams
{
    float fDeltaTime;
    float fElapsedTime;
    BSJobs::JobList* pAnimJobList;
    BSJobs::JobList* pPostRenderJobList;
};

namespace CELLJobs
{
unsigned int AddJobData(float afTime, BSPointerHandle<TESObjectREFR> aRef, NiAVObject* ap3D, bool abForceTransUpdate);
void SceneGraphUpdateJob(void* apData);
void PostRenderUpdateJob(void* apData);
void Queue3D(NiAVObject* ap3D, const RunAnimationsParams& arParams, bool abForceTransUpdate);
}

// Scoped thread memory context: saves the thread's context, sets a new one, restores it on exit.
struct MemContextScope
{
    MemContextScope(uint32_t auiContext) { uiOld = etMemContextS_2; etMemContextS_2 = auiContext; }
    ~MemContextScope() { etMemContextS_2 = uiOld; }
    uint32_t uiOld;
};

// src: PC_PDB_2019 0x1403ac500
void CELLJobs::Queue3D(NiAVObject* ap3D, const RunAnimationsParams& arParams, bool abForceTransUpdate)
{
    if (ap3D && ap3D->GetBit3())
    {
        MemContextScope kScope(0x67);
        unsigned int uiIndex = AddJobData(arParams.fElapsedTime, BSUntypedPointerHandle_21_5_hNull, ap3D, abForceTransUpdate);
        arParams.pAnimJobList->AddJob(SceneGraphUpdateJob, (void*)(uintptr_t)uiIndex, 0);
        arParams.pPostRenderJobList->AddJob(PostRenderUpdateJob, (void*)(uintptr_t)uiIndex, 0);
    }
}
}   // namespace ns_CELLJobs_Queue3D

// @f4 0x1403ac9c0
namespace ns_CELLJobs_AddJobData {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESObjectREFR;
class NiObjectNET;

// A scene graph object, reference counted.  src: PC_PDB_2019 (NiRefObject layout)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// Holds a reference to a NiAVObject.  src: PC_PDB_2019 (NiPointer)
class Unknown_Ptr {
public:
    Unknown_Ptr(NiAVObject* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    Unknown_Ptr(const Unknown_Ptr& other) : m_pObject(other.m_pObject)
    {
        NiAVObject* held = other.m_pObject;
        if (held) {
            held->IncRefCount();
        }
        m_pObject = held;
    }
    ~Unknown_Ptr()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiAVObject* m_pObject;
};

// The flags of a model's BSX extra data.  src: PC_PDB_2019 (NiExtraData, NiIntegerExtraData, BSXFlags layouts)
class BSXFlags {
public:
    virtual ~BSXFlags();

    static BSXFlags* Find(NiObjectNET* apObject);

    uint32_t m_uiRefCount;
    const char* m_kName;
    uint32_t m_iValue;
};

// A handle into the object handle table.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}

    uint32_t iBits;
};

// A typed handle.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

namespace CELLJobs {

// A reference whose 3D is updated by the animated-reference jobs.  src: PC_PDB_2019 (CELLJobs::AnimatedRefJobData)
struct AnimatedRefJobData {
    AnimatedRefJobData(float afTime, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, NiAVObject* ap3D, bool abAllowTransformUpdates)
        : sp3D(ap3D), hRef(aHandle), fTime(afTime), uiFlags(0), bAllowTransformUpdates(abAllowTransformUpdates)
    {
        if (!bAllowTransformUpdates) {
            BSXFlags* pFlags = BSXFlags::Find(reinterpret_cast<NiObjectNET*>(ap3D));
            bAllowTransformUpdates = pFlags && (static_cast<uint8_t>(pFlags->m_iValue >> 8) & 1);
        }
    }

    Unknown_Ptr sp3D;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    float fTime;
    uint32_t uiFlags;
    bool bAllowTransformUpdates;
};

uint32_t AddJobData(float aElapsedTime, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, NiAVObject* ap3D, bool abAllowTransUpdate);

}

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<CELLJobs::AnimatedRefJobData> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    CELLJobs::AnimatedRefJobData& operator[](uint32_t index) { return static_cast<CELLJobs::AnimatedRefJobData*>(data)[index]; }
};

// The data of the animated-reference jobs.
extern Unknown_Array CELLJobs_AnimatedRefJobDataA;

// Queues a reference's 3D for the animated-reference jobs; returns its index.
// src: PC_PDB_2019 0x1403ac9c0
uint32_t CELLJobs::AddJobData(float aElapsedTime, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, NiAVObject* ap3D, bool abAllowTransUpdate)
{
    AnimatedRefJobData data(aElapsedTime, aHandle, ap3D, abAllowTransUpdate);
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &CELLJobs_AnimatedRefJobDataA;
    uint32_t index = CELLJobs_AnimatedRefJobDataA.BSTArrayBase::AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), CELLJobs_AnimatedRefJobDataA.capacity, sizeof(AnimatedRefJobData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (&CELLJobs_AnimatedRefJobDataA[index]) AnimatedRefJobData(data);
    return index;
}
}   // namespace ns_CELLJobs_AddJobData

// @f4 0x1403ae880
namespace ns_TESObjectCELL_UpdateManagedNodes {
extern __declspec(thread) unsigned int etMemContextS_2;
struct MemoryContextScope {
  unsigned int uiPrevious;
  explicit MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
  ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
};

class NiColor {
public:
  float r, g, b;
  NiColor() {}
};
extern const NiColor NiColor_WHITE;

inline unsigned char RedOf(unsigned int c) { return static_cast<unsigned char>(c); }
inline unsigned char GreenOf(unsigned int c) { return static_cast<unsigned char>(static_cast<unsigned short>(c) >> 8); }
inline unsigned char BlueOf(unsigned int c) { return static_cast<unsigned char>(c >> 16); }
inline void SetColor(NiColor &arColor, unsigned int c) {
  arColor.r = RedOf(c) * (1.0f / 255.0f);
  arColor.g = GreenOf(c) * (1.0f / 255.0f);
  arColor.b = BlueOf(c) * (1.0f / 255.0f);
}
inline void ModulateColor(NiColor &arColor, unsigned int c) {
  arColor.r *= RedOf(c) * (1.0f / 255.0f);
  arColor.g *= GreenOf(c) * (1.0f / 255.0f);
  arColor.b *= BlueOf(c) * (1.0f / 255.0f);
}

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  void Set(T *apObject) {
    T *pold = m_pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long m_uiRefCount;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
struct BSHandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned int uiindex = aHandle.uiHandle & 0x1fffff;
      unsigned int uiage = aHandle.uiHandle & 0x3e00000;
      BSHandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiindex];
      spSmartPointerOut.Set(static_cast<T *>(entry.pObject));
      if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiage ||
          (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != uiindex) {
        spSmartPointerOut.Set(0);
        aHandle.uiHandle = 0;
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.m_pObject != 0;
  }
};

class NiLight : public NiRefObject {
public:
  char avObject[0x11c];
  NiColor m_kDiff;
};
struct REFR_LIGHT {
  NiPointer<NiLight> spLight;
  NiPointer<NiRefObject> spShadow;
  float fFade;
};

class TESBoundObject : public TESForm {};
struct OBJ_LIGH {
  int time;
  unsigned int radius;
  unsigned int color;
};
class TESObjectLIGH : public TESBoundObject {
public:
  char components[0x128];
  OBJ_LIGH data;
  char more[0x4c];
  NiColor EmittanceColor;
};

class TESWeather : public TESForm {
public:
  enum ColorTime {};
  enum ColorType { COLOR_TYPE_EFFECT_LIGHTING = 9 };
};
class TESRegion : public TESForm {
public:
  char regionData[0x18];
  TESWeather *pCurrentWeather;
  NiColor EmittanceColor;
  TESWeather *SelectWeather() const;
  void SetCurrentWeather(TESWeather *apWeather);
};
extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);

enum { FORM_ID_LIGH = 0x22, FORM_ID_REGN = 0x3d };

class Sky {
public:
  struct COLOR_BLEND {
    unsigned int data[8];
  };
  char skyData[0x378];
  float fFlash;
  static Sky *GetInstance();
  void FillColorBlend(COLOR_BLEND &aColorBlend, TESWeather::ColorTime &aeTime1, TESWeather::ColorTime &aeTime2,
                      float aWeatherPct);
  void FillColorBlendColors(COLOR_BLEND &aColorBlend, TESWeather *apCurrentWeather, TESWeather *apLastWeather,
                            TESWeather::ColorType aeColorType, TESWeather::ColorTime &aeTime1,
                            TESWeather::ColorTime &aeTime2);
  void SetColor(NiColor &aColor, COLOR_BLEND *apColorBlend, float afAddFlash) const;
};
extern Setting fWeatherFlashDirectional_2;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0xb0];
  TESBoundObject *pObjectReference;
  TESForm *GetEmittanceSource();
  bool GetLight(REFR_LIGHT &arLightOut) const;
};

class TES {
public:
  char tesData[0x48];
  TESForm *pEmittanceSource;
};
extern TES *BSTSingletonSDMBase_pinstanceS_44;

class BSTScatterTableIteratorBase {
public:
  ~BSTScatterTableIteratorBase() {}
};

template <class K, class V, template <class, class> class Table> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *pNext;
  };
  static bool AtOccupiedOrEnd(const Entry *e, const Entry *l) { return e >= l || e->pNext; }
  struct iterator : BSTScatterTableIteratorBase {
    Entry *pCurrent;
    Entry *pEnd;
    iterator(Entry *e, Entry *l) : pCurrent(e), pEnd(l) {}
    void operator++() {
      do {
        ++pCurrent;
      } while (pCurrent < pEnd && !pCurrent->pNext);
    }
    bool operator!=(const iterator &rhs) const { return pCurrent != rhs.pCurrent; }
    void Get(K &arKey, V &arValue) const {
      if (pCurrent) {
        arKey = pCurrent->key;
        arValue = pCurrent->value;
      }
    }
  };
  char policy[0xc];
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  Entry *pSentinel;
  void *pAllocator;
  Entry *pEntries;
  iterator begin() {
    Entry *e = 0;
    Entry *l = 0;
    if (pEntries) {
      l = pEntries + uiSize;
      e = pEntries;
      while (!AtOccupiedOrEnd(e, l))
        ++e;
    }
    return iterator(e, l);
  }
  iterator end() {
    Entry *l = pEntries ? pEntries + uiSize : 0;
    return iterator(l, l);
  }
};

struct LOADED_CELL_DATA {
  BSTHashMap<ObjectRefHandle, TESForm *, BSTDefaultScatterTable> EmittanceSourceRefMap;
  BSTHashMap<ObjectRefHandle, NiRefObject *, BSTDefaultScatterTable> EmittanceLightRefMap;
};

class TESObjectCELL : public TESForm {
public:
  char cellData[0xb0];
  LOADED_CELL_DATA *pLoadedData;
  void UpdateActivateParents();
  void UpdateAllRefsLoaded();
  void UpdateManagedNodes(float afTime);
};

static __forceinline TESWeather *GetRegionWeather(TESRegion *apRegion) {
  TESWeather *pweather = apRegion->pCurrentWeather;
  if (!pweather) {
    pweather = apRegion->SelectWeather();
    apRegion->SetCurrentWeather(pweather);
    if (!pweather)
      pweather = dynamic_cast<TESWeather *>(TESForm_GetFormByNumericID(0x15e));
  }
  return pweather;
}

// src: PC_PDB_2019 0x1403ae880
void TESObjectCELL::UpdateManagedNodes(float afTime) {
  MemoryContextScope context(0x67);
  UpdateActivateParents();
  if (pLoadedData) {
    for (BSTHashMap<ObjectRefHandle, TESForm *, BSTDefaultScatterTable>::iterator iter = pLoadedData->EmittanceSourceRefMap.begin(),
                                                                                    last = pLoadedData->EmittanceSourceRefMap.end();
         iter != last;) {
      ObjectRefHandle href(BSUntypedPointerHandle_21_5_hNull);
      TESForm *psource = 0;
      iter.Get(href, psource);
      ++iter;
      if (psource) {
        const ENUM_FORM_ID eformtype = static_cast<ENUM_FORM_ID>(psource->cFormType);
        switch (eformtype) {
        case FORM_ID_REGN: {
          TESRegion *pregion = static_cast<TESRegion *>(psource);
          TESWeather *pweather = GetRegionWeather(pregion);
          if (pweather) {
            Sky *psky = Sky::GetInstance();
            Sky::COLOR_BLEND colorblend;
            TESWeather::ColorTime aeTime1;
            TESWeather::ColorTime aeTime2;
            psky->FillColorBlend(colorblend, aeTime1, aeTime2, 1.0f);
            psky->FillColorBlendColors(colorblend, pweather, pweather, TESWeather::COLOR_TYPE_EFFECT_LIGHTING, aeTime1,
                                       aeTime2);
            psky->SetColor(pregion->EmittanceColor, &colorblend, fWeatherFlashDirectional_2.uValue.f * psky->fFlash);
          }
          break;
        }
        case FORM_ID_LIGH: {
          TESObjectLIGH *plight = static_cast<TESObjectLIGH *>(psource);
          SetColor(plight->EmittanceColor, plight->data.color);
          break;
        }
        }
      }
    }
    for (BSTHashMap<ObjectRefHandle, NiRefObject *, BSTDefaultScatterTable>::iterator iter = pLoadedData->EmittanceLightRefMap.begin(),
                                                                                        last = pLoadedData->EmittanceLightRefMap.end();
         iter != last;) {
      ObjectRefHandle href(BSUntypedPointerHandle_21_5_hNull);
      NiRefObject *pnode = 0;
      iter.Get(href, pnode);
      ++iter;
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
      if (pnode && spref) {
        NiColor emitcolor(NiColor_WHITE);
        TESForm *psource = spref->GetEmittanceSource();
        if (!psource)
          psource = BSTSingletonSDMBase_pinstanceS_44->pEmittanceSource;
        if (psource) {
          const ENUM_FORM_ID eformtype = static_cast<ENUM_FORM_ID>(psource->cFormType);
          switch (eformtype) {
          case FORM_ID_REGN: {
            TESRegion *pregion = static_cast<TESRegion *>(psource);
            TESWeather *pweather = GetRegionWeather(pregion);
            if (pweather) {
              Sky *psky = Sky::GetInstance();
              Sky::COLOR_BLEND colorblend;
              TESWeather::ColorTime aeTime1;
              TESWeather::ColorTime aeTime2;
              psky->FillColorBlend(colorblend, aeTime1, aeTime2, 1.0f);
              psky->FillColorBlendColors(colorblend, pweather, 0, TESWeather::COLOR_TYPE_EFFECT_LIGHTING, aeTime1,
                                         aeTime2);
              psky->SetColor(emitcolor, &colorblend, fWeatherFlashDirectional_2.uValue.f * psky->fFlash);
            }
            break;
          }
          case FORM_ID_LIGH:
            SetColor(emitcolor, static_cast<TESObjectLIGH *>(psource)->data.color);
            break;
          }
        }
        if (spref->pObjectReference->cFormType == FORM_ID_LIGH) {
          ModulateColor(emitcolor, static_cast<TESObjectLIGH *>(spref->pObjectReference)->data.color);
          REFR_LIGHT lightData;
          if (spref->GetLight(lightData) && lightData.spLight)
            lightData.spLight->m_kDiff = emitcolor;
        }
      }
    }
  }
  UpdateAllRefsLoaded();
}
}   // namespace ns_TESObjectCELL_UpdateManagedNodes

// @f4 0x1403af440
namespace ns_TESObjectCELL_SetFormEditorID {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Target;
void ExtraDataList_SetEditorID(Target* target, const char* name);

struct Cell {
    char pad[0x48];
    Target* target;
};

bool TESObjectCELL_SetFormEditorID(Cell* self, const char* name)
{
    ScopedMemoryContext context(0x62);
    if (strlen(name))
        ExtraDataList_SetEditorID(self->target, name);
    return true;
}
}   // namespace ns_TESObjectCELL_SetFormEditorID

// @f4 0x1403aff30
namespace ns_TESObjectCELL_CreateCellData {
// src: PC_PDB_2019 0x1403aff30

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class EXTERIOR_DATA {
public:
    EXTERIOR_DATA() : iCellX(0), iCellY(0), pUnknown08(0), pUnknown10(0), pUnknown18(0), fUnknown20(0.0f), bUnknown24(false) {}
    ~EXTERIOR_DATA();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    int32_t iCellX;        // 0x00
    int32_t iCellY;        // 0x04
    void* pUnknown08;      // 0x08
    void* pUnknown10;      // 0x10
    void* pUnknown18;      // 0x18
    float fUnknown20;      // 0x20
    bool bUnknown24;       // 0x24
};

class INTERIOR_DATA {
public:
    INTERIOR_DATA();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char pad000[0x8c];
};

class TESObjectCELL {
public:
    void CreateCellData();
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    unsigned char pad000[0x40];
    unsigned short sCellFlags;   // 0x40
    unsigned char pad042[0xe];
    union {
        void* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };                           // 0x50
};

void TESObjectCELL::CreateCellData()
{
    MemoryContextScope kContext(0x67);
    if (pCellData) {
        if (IsInterior())
            delete pCellDataInterior;
        else
            delete pCellDataExterior;
        pCellData = 0;
    }
    if (IsInterior())
        pCellDataInterior = new INTERIOR_DATA;
    else
        pCellDataExterior = new EXTERIOR_DATA;
}
}   // namespace ns_TESObjectCELL_CreateCellData

// @f4 0x1403b15f0
namespace ns_TESObjectCELL_SetLand {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS_2; etMemContextS_2 = v; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
};

class TESObjectLAND
{
public:
    virtual ~TESObjectLAND();
};

class TESObjectCELL
{
public:
    void SetLand(TESObjectLAND* apLand);

    char pad00[0x40];
    unsigned short sCellFlags;      // 0x40
    char pad42[0x16];
    TESObjectLAND* pCellLand;       // 0x58
};

// src: PC_PDB_2019 0x1403b15f0
void TESObjectCELL::SetLand(TESObjectLAND* apLand)
{
    if (!(sCellFlags & 1) && pCellLand != apLand)
    {
        ScopedMemoryContext scope(0x69);
        delete pCellLand;
        pCellLand = apLand;
    }
}
}   // namespace ns_TESObjectCELL_SetLand

// @f4 0x1403b17d0
namespace ns_TESObjectCELL_ReplaceNavmeshByID {
class TESFile;
class NavMesh;
// Holds one reference taken by the constructor; the receiving array owns it.
struct PtrHolder {
    NavMesh* pPtr;
    PtrHolder(NavMesh* p);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

extern "C" void TESObjectCELL_CellRefLockEnter(void* self);
extern "C" uint32_t NavMeshArray_AddNavMesh(void* self, PtrHolder* h, bool flag);

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    BSTSmartPointer& operator=(T* pNew) {
        if (pPtr != pNew) {
            if (pNew) _InterlockedIncrement(&pNew->refCount);
            T* pOld = pPtr;
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->refCount) == 0) pOld->DeleteThis(1);
        }
        return *this;
    }
    ~BSTSmartPointer() {
        if (pPtr && _InterlockedDecrement(&pPtr->refCount) == 0)
            pPtr->DeleteThis(1);
    }
    T* pPtr;
};

class TESFile {
public:
    uint8_t unk[0x338];
};
extern uint32_t MaskDwordAt334By1(const uint32_t* file);

class TESForm {
public:
    virtual void DeleteThis(unsigned flags);
    TESFile* GetFile(int idx);
    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
};

class NavMesh : public TESForm {
public:
    uint8_t unk18[0x18];
    volatile long refCount;
};

typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> NavMeshPtr;

inline PtrHolder::PtrHolder(NavMesh* p) : pPtr(p) { if (p) _InterlockedIncrement(&p->refCount); }

class ObjArray {
public:
    uint32_t Add(PtrHolder* h, bool flag);
};

class NavMeshArray : public ObjArray {
public:
    NavMesh** data;
    uint8_t unk08[8];
    uint32_t count;
    void RemoveNavMesh(NavMeshPtr mesh);
    NavMesh* FindByID(uint32_t id) {
        for (uint32_t i = 0; i < count; ++i) {
            if (data[i]->iFormID == id)
                return data[i];
        }
        return 0;
    }
};

class TESObjectCELL {
public:
    void CellRefLockEnter();
    bool ReplaceNavmeshByID(unsigned int auiOldNavmeshID, const NavMeshPtr& arspNewMesh);

    uint8_t unk00[0x40];
    uint16_t sCellFlags;
    uint8_t unk42[0x26];
    NavMeshArray* pNavMeshes;
    uint8_t unk70[0x50];
    BSSpinLock kSpinLock;
};

// src: PC_PDB_2019 0x1403b17d0
bool TESObjectCELL::ReplaceNavmeshByID(unsigned int auiOldNavmeshID, const NavMeshPtr& arspNewMesh) {
    bool replaced = false;
    TESObjectCELL_CellRefLockEnter(this);
    NavMeshArray* pArray = pNavMeshes;
    if (pArray) {
        NavMeshArray_ArrayAccessLock.LockForRead();
        NavMeshPtr spOld(pArray->FindByID(auiOldNavmeshID));
        NavMeshArray_ArrayAccessLock.UnlockRead();
        NavMesh* old = spOld.pPtr;
        if ((old->GetFile(-1) && !static_cast<uint8_t>(MaskDwordAt334By1(reinterpret_cast<const uint32_t*>(old->GetFile(-1))))) || (sCellFlags & 0x10)) {
            PtrHolder holder(arspNewMesh.pPtr);
            NavMeshArray_AddNavMesh(pNavMeshes, &holder, true);
            pNavMeshes->RemoveNavMesh(spOld);
            replaced = true;
        }
    }
    kSpinLock.Unlock();
    return replaced;
}
}   // namespace ns_TESObjectCELL_ReplaceNavmeshByID

// @f4 0x1403b1af0
namespace ns_TESObjectCELL_AttachToWorld {
// Switches the thread's memory context; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class NiAVObject;

// src: RTTI. Only the slots this unit calls are named; the rest keep their vtable index.
class NiNode {
public:
    virtual ~NiNode();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);   // slot 58, src: modding community
};

// Intrusive reference-counted pointer.  src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        T* object = other.m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectCELL;
class BSPortalGraph;
class bhkWorld;
class TESObjectLAND;

// src: PC_PDB_2019 (class name)
struct CellAttachDetachEvent {
    TESObjectCELL* pCell;
    int iType;
};

namespace CellAttachDetachEventSource {
    void NotifyCellAttachDetach(const CellAttachDetachEvent& event);
}

// src: PC_PDB_2019 (class name)
class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool ignoreBuffered);

    struct LoadedArea {
        uint8_t unk00[0x40];
        bool bDirty;
    };

    uint8_t unk000[0x58];
    TESObjectCELL* pInteriorCell;
    uint8_t unk060[0x130 - 0x60];
    LoadedArea* pLoadedArea;
};

// src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    bhkWorld* GetbhkWorld() const;
};

// src: PC_PDB_2019 (class name)
class bhkWorld {
public:
    uint8_t unk000[0x172];
    bool bWaitForCollision;
};

// src: PC_PDB_2019 (class name)
class ExteriorCellSingleton {
public:
    bhkWorld* pWorld;
};

// src: PC_PDB_2019 (class name)
class BGSLargeRefData {
public:
    void HandleCellAttachDetach(TESObjectCELL* cell, bool attach);
};

// src: PC_PDB_2019 (class name)
class TESWorldSpace {
public:
    BSPortalGraph* GetPortalGraph();

    uint8_t unk000[0x258];
    BGSLargeRefData kLargeRefData;
};

// src: PC_PDB_2019 (class name)
class ShadowSceneNode {
public:
    void SetPortalGraph(BSPortalGraph* graph);
};

// src: PC_PDB_2019 (class name)
class NavMeshObstacleManager {
public:
    void QueueUpdateAllObstacle();
};

// src: PC_PDB_2019 (class name)
class BGSGrassManager {
public:
    void AddCellGrass(TESObjectCELL& cell, volatile bool* cancel);

    bool unk00;
    bool bUseTasks;
};

// src: PC_PDB_2019 (class name)
class AddCellGrassTask {
public:
    static void CreateGrassLoadTaskForCell(TESObjectCELL& cell);
};

// src: PC_PDB_2019 (class name)
struct LOADED_CELL_DATA {
    uint8_t unk000[0x1b8];
    BSPortalGraph* pPortalGraph;
    uint8_t unk1C0[0x1f8 - 0x1c0];
    uint64_t uiGrassTime;
    uint8_t unk200[0x208 - 0x200];
    int iGrassState;
    int iVisState;
};

struct GameSettingsFlags {
    uint8_t unk000[0xe00];
    uint8_t ucFlags;
};

extern TES* tes_2;
extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern bool TES_bCollisionDisable;
extern ShadowSceneNode* BSShaderManager_St;
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_41;
extern float BSFadeNode_fFadeInTime;
extern const float real_447a0000;
extern uint64_t appTimer_uiLastTime;
extern uint32_t uDistantObjectExtraHideDelayMS_uValue_str;
extern GameSettingsFlags* pPlayer_2;
extern BGSGrassManager* BSTSingletonSDMBase_pinstanceS_29;

// src: PC_PDB_2019 (class name)
class TESObjectCELL : public TESForm {
public:
    void AttachToWorld(NiNode* apRoot);
    void AttachCombinedObjectArt();
    NiNode* Load3D();
    void SetupCellHfCollision();
    void AttachToPortalGraph();
    void SetWaterObjectsDisabled(bool disabled);
    void LoadAndAttachVisibilityData();

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool IsDestroyed() const { return (iFormFlags >> 13) & 1; }
    BSPortalGraph* GetPortalGraph() const
    {
        if (pLoadedData && pLoadedData->pPortalGraph) {
            return pLoadedData->pPortalGraph;
        }
        if (!IsInterior() && pWorldSpace) {
            return pWorldSpace->GetPortalGraph();
        }
        return nullptr;
    }

private:
    void CellRefLockEnter();
    void AttachToWorldRefHelper(const NiPointer<TESObjectREFR>& ref, bool notCurrent) const;

public:
    uint8_t unk020[0x40 - 0x20];
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    NiPointer<TESObjectREFR>* pReferences;   // ReferencesA (BSTArray data)
    uint32_t uiReferenceCapacity;
    uint32_t pad7C;
    uint32_t uiReferenceCount;
    uint32_t pad84;
    uint8_t unk088[0xc0 - 0x88];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

// src: PC_PDB_2019 0x1403b1af0
void TESObjectCELL::AttachToWorld(NiNode* apRoot)
{
    MemoryContextScope context(103);
    CellAttachDetachEvent preAttach = { this, 0 };
    CellAttachDetachEventSource::NotifyCellAttachDetach(preAttach);
    if (tes_2->IsCellLoaded(this, false)) {
        AttachCombinedObjectArt();
    }
    NiNode* node = Load3D();
    cCellState = 7;
    apRoot->AttachChild(reinterpret_cast<NiAVObject*>(node), true);
    bhkWorld* world = IsInterior() ? spExtraList->GetbhkWorld() : BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pWorld;
    if (world) {
        if (!IsInterior()) {
            SetupCellHfCollision();
        }
        world->bWaitForCollision = !TES_bCollisionDisable;
    }
    if (!IsInterior() && pWorldSpace) {
        pWorldSpace->kLargeRefData.HandleCellAttachDetach(this, true);
    }
    BSPortalGraph* graph = GetPortalGraph();
    if (!IsDestroyed()) {
        BSShaderManager_St->SetPortalGraph(graph);
    }
    AttachToPortalGraph();
    TES* tes = tes_2;
    const bool notCurrent = IsInterior() ? tes->pInteriorCell != this : tes->pInteriorCell != nullptr;
    CellRefLockEnter();
    for (int64_t i = static_cast<int>(uiReferenceCount - 1); i >= 0; --i) {
        NiPointer<TESObjectREFR> spref(pReferences[i]);
        if (spref) {
            AttachToWorldRefHelper(spref, notCurrent);
        }
    }
    kSpinLock.Unlock();
    BSTSingletonSDMBase_pinstanceS_41->QueueUpdateAllObstacle();
    SetWaterObjectsDisabled(false);
    bCellDetached = false;
    CellAttachDetachEvent attached = { this, 1 };
    CellAttachDetachEventSource::NotifyCellAttachDetach(attached);
    if (!IsInterior() && pLoadedData) {
        if (pLoadedData->iGrassState == 0) {
            pLoadedData->uiGrassTime = static_cast<uint64_t>(real_447a0000 * BSFadeNode_fFadeInTime) + appTimer_uiLastTime + uDistantObjectExtraHideDelayMS_uValue_str;
        } else {
            pLoadedData->uiGrassTime = static_cast<uint64_t>(-1);
        }
        if (!(pPlayer_2->ucFlags & 0x10) && pCellLand && pLoadedData) {
            if (BSTSingletonSDMBase_pinstanceS_29->bUseTasks) {
                bool cancel = false;
                BSTSingletonSDMBase_pinstanceS_29->AddCellGrass(*this, &cancel);
            } else {
                AddCellGrassTask::CreateGrassLoadTaskForCell(*this);
            }
        }
    }
    LoadAndAttachVisibilityData();
    if (tes_2 && tes_2->pLoadedArea) {
        tes_2->pLoadedArea->bDirty = true;
    }
    if (pLoadedData && !notCurrent) {
        pLoadedData->iVisState = 3;
    }
    context.Restore();
}
}   // namespace ns_TESObjectCELL_AttachToWorld

// @f4 0x1403b39a0
namespace ns_TESObjectCELL_IsLastLockListActorLeaving {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    // slots 0x08..0x50 are not used here
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspOtherCell) const;
    long uiRefCount;
};

class BSNavmeshInfo;
class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class TESObjectCELL;

class Pathing
{
public:
    bool GetPathingCell(TESObjectCELL* apCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspCell);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_3;   // Pathing::pinstanceS

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// Actor::GetCurrentPathfindingGoal
bool Actor_GetCurrentPathfindingGoal_BSPathingLocation(Actor* apActor, BSPathingLocation& arGoal);

class TESFullName
{
public:
    virtual ~TESFullName();
    const char* cFullName;
};

class EXTERIOR_DATA;
class INTERIOR_DATA;
class TESObjectLAND;
class NavMeshArray;

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    bool GetActorInLockList(Actor& arActor) const;
    bool IsLastLockListActorLeaving(Actor& arActor);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
};

// src: PC_PDB_2019 0x1403b39a0
bool TESObjectCELL::IsLastLockListActorLeaving(Actor& arActor)
{
    bool bResult = GetActorInLockList(arActor);
    if (bResult) {
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spthisPathingCell;
        if (BSTSingletonSDMBase_pinstanceS_3->GetPathingCell(this, spthisPathingCell) && spthisPathingCell.pPtr) {
            for (int i = (int)ReferencesA.size - 1; i >= 0; --i) {
                TESObjectREFR* pRef = ReferencesA[i];
                if (pRef) {
                    NiPointer<TESObjectREFR> spRef(pRef);
                    Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                    if (pActor && pActor != &arActor && GetActorInLockList(*pActor)) {
                        BSPathingLocation goal;
                        if (!Actor_GetCurrentPathfindingGoal_BSPathingLocation(pActor, goal) || spthisPathingCell->IsInSameSpace(goal.GetCell())) {
                            bResult = false;
                            i = -1;
                        }
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_TESObjectCELL_IsLastLockListActorLeaving

// @f4 0x1403b42e0
namespace ns_TESObjectCELL_DetachCombinedObjectArt {
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // thread flag at TLS offset 0x1539: the world is already locked

class NiAVObject;

class NiNode : public NiRefObject
{
public:
    virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09();
    virtual void vf0a(); virtual void vf0b(); virtual void vf0c(); virtual void vf0d();
    virtual void vf0e(); virtual void vf0f(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf1a(); virtual void vf1b(); virtual void vf1c(); virtual void vf1d();
    virtual void vf1e(); virtual void vf1f(); virtual void vf20(); virtual void vf21();
    virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf2a(); virtual void vf2b(); virtual void vf2c(); virtual void vf2d();
    virtual void vf2e(); virtual void vf2f(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf3a(); virtual void vf3b(); virtual void vf3c();
    virtual void DetachChild(NiAVObject* apChild); // slot 61 (+0x1e8)
};

class NiAVObject : public NiRefObject
{
public:
    uint8_t aObjectPad[0x18];   // +0x10..0x27
    NiNode* pParent;            // +0x28
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObj = 0) : m_pObject(apObj)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& arOther)
    {
        if (this != &arOther)
            pEntry = arOther.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arRhs) const { return pEntry != arRhs.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        return (size == 0) ? 0 : static_cast<T*>(data);
    }

    BSTArrayIterator<T> end()
    {
        return (size == 0) ? 0 : static_cast<T*>(data) + size;
    }

    void Clear()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems)
        {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

class hknpBSWorld;

extern void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);

class bhkWorld
{
public:
    static bool RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abImmediate);

    uint8_t aPad00[0x60];
    hknpBSWorld* pWorld; // +0x60
};

struct hknpBSWorldScopedLock
{
    enum LockMode
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    hknpBSWorldScopedLock(bhkWorld* apBhkWorld, LockMode aeMode)
        : eMode(aeMode)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apBhkWorld)
            {
                pWorld = apBhkWorld->pWorld;
                if (pWorld)
                    hknpBSWorld_markForWrite(pWorld);
                return;
            }
        }
        else
        {
            eMode = kNone;
        }
        pWorld = 0;
    }

    ~hknpBSWorldScopedLock()
    {
        if (pWorld)
        {
            if (eMode == kRead)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    LockMode eMode;
};

extern bhkWorld** BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

class ExtraDataList
{
public:
    bhkWorld* GetbhkWorld() const;
};

class BSPortalGraph
{
public:
    void DetachAlwaysRenderChild(NiAVObject* apObject);
};

class TESWorldSpace
{
public:
    BSPortalGraph* GetPortalGraph();
};

class BGSCombinedCellGeometryDB_Data
{
public:
    virtual ~BGSCombinedCellGeometryDB_Data();
    uint8_t aPad08[0x28];
    uint32_t uiRefCount; // +0x30
};

namespace BGSCombinedCellGeometryDB
{
    class Data;
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class TraitsT>
    class EntryDB;

    template <class TraitsT, class DBT>
    class EntryDBTraits
    {
    public:
        struct CArgs {};
    };

    template <class DataT, class ArgsT>
    class Entry;

    template <class EntryT>
    class EntryQueue
    {
    public:
        void Push(EntryT* apEntry);

        uint64_t aQueueData[3]; // 0x18 bytes
    };
}

typedef BSResource::Entry<
    BGSCombinedCellGeometryDB::Data*,
    BSResource::EntryDBTraits<
        BGSCombinedCellGeometryDB::DBTraits,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>
    CombinedGeoEntry;

struct CombinedGeoQueueTable
{
    BSResource::EntryQueue<CombinedGeoEntry> aQueues[0x80];
    uint32_t uiCurQueue; // +0xc00 (+0x1580 in DB)
};

struct CombinedGeoEntryDB
{
    uint8_t aPad00[0x980];
    CombinedGeoQueueTable Queues;
};

extern CombinedGeoEntryDB* BSTSingletonSDMBase_pinstanceS_61;

struct LOADED_CELL_DATA
{
    uint8_t aPad00[0xc0];
    BSTArray<NiPointer<NiAVObject> > CombinedObjects;   // +0xc0 (size 0x18: 0xc0..0xd8)
    uint8_t aPadD8[0xb0];                               // +0xd8..0x188
    CombinedGeoEntry* pCombinedGeoEntry;                // +0x188
    BGSCombinedCellGeometryDB_Data* pCombinedGeoData;   // +0x190
    uint8_t aPad198[0x20];                              // +0x198..0x1b8
    BSPortalGraph* pPortalGraph;                        // +0x1b8
    uint8_t aPad1C0[0x28];                              // +0x1c0..0x1e8
    NiAVObject* pCombinedCollisionNode;                 // +0x1e8
    uint8_t aPad1F0[0x20];                              // +0x1f0..0x210
    uint32_t uiCombinedState;                           // +0x210
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t pName; // +0x08 (total 0x10)
};

class TESObjectCELL;

struct EmptyFunctor {};

extern void BSVisit_TraverseScenegraphNPCollision_lambda_d5143600(NiAVObject* apObject, const EmptyFunctor& arFunctor);
extern void BSVisit_TraverseScenegraphNPCollision_lambda_82343323(NiAVObject* apObject, const EmptyFunctor& arFunctor);
extern void TESObjectCELL_ForEachCombinedRef_lambda_30bdec80(TESObjectCELL* apCell, const EmptyFunctor& arFunctor);

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void UnregisterCombinedObjectVisibility();
    void DetachCombinedObjectArt();

    BSSpinLock GrassCreateLock;             // +0x30
    BSSpinLock GrassTaskLock;               // +0x38
    uint16_t sCellFlags;                    // +0x40
    uint16_t sCellGameFlags;                // +0x42
    uint8_t cCellState;                     // +0x44
    bool bAutoWaterLoaded;                  // +0x45
    bool bCellDetached;                     // +0x46
    uint8_t cPad47;                         // +0x47
    ExtraDataList* spExtraList;              // +0x48
    uint8_t aPad50[0x78];                   // +0x50..0xc8
    TESWorldSpace* pWorldSpace;             // +0xc8
    LOADED_CELL_DATA* pLoadedData;          // +0xd0
};

// src: PC_PDB_2019 0x1403b42e0
void TESObjectCELL::DetachCombinedObjectArt()
{
    if (!pLoadedData)
        return;

    UnregisterCombinedObjectVisibility();

    bhkWorld* pBhkWorld;
    if (sCellFlags & 1)
        pBhkWorld = spExtraList->GetbhkWorld();
    else
        pBhkWorld = *BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

    BSPortalGraph* pPortalGraph;
    if (pLoadedData && pLoadedData->pPortalGraph)
        pPortalGraph = pLoadedData->pPortalGraph;
    else if (!(sCellFlags & 1) && pWorldSpace)
        pPortalGraph = pWorldSpace->GetPortalGraph();
    else
        pPortalGraph = 0;

    hknpBSWorldScopedLock worldLock(pBhkWorld, hknpBSWorldScopedLock::kWrite);

    BSTArray<NiPointer<NiAVObject> >& rObjects = pLoadedData->CombinedObjects;
    BSTArrayIterator<NiPointer<NiAVObject> > iter(0);
    BSTArrayIterator<NiPointer<NiAVObject> > iterEnd(0);
    for (iter = rObjects.begin(), iterEnd = rObjects.end(); iter != iterEnd; ++iter)
    {
        NiPointer<NiAVObject> spObj(*iter);
        if (spObj.m_pObject)
        {
            if (spObj.m_pObject->pParent)
                spObj.m_pObject->pParent->DetachChild(spObj.m_pObject);
            else if (pPortalGraph)
                pPortalGraph->DetachAlwaysRenderChild(spObj.m_pObject);

            if (pBhkWorld)
            {
                bhkWorld::RemoveObjects(spObj.m_pObject, true, false);
                BSVisit_TraverseScenegraphNPCollision_lambda_d5143600(spObj.m_pObject, EmptyFunctor());
            }
        }
    }

    pLoadedData->CombinedObjects.Clear();

    if (pBhkWorld)
    {
        NiAVObject* pCollNode = pLoadedData->pCombinedCollisionNode;
        if (pCollNode)
        {
            bhkWorld::RemoveObjects(pCollNode, true, false);
            BSVisit_TraverseScenegraphNPCollision_lambda_82343323(pLoadedData->pCombinedCollisionNode, EmptyFunctor());
        }
    }

    BGSCombinedCellGeometryDB_Data* pGeoData = pLoadedData->pCombinedGeoData;
    if (pGeoData)
    {
        pLoadedData->pCombinedGeoData = 0;
        if (_InterlockedDecrement(reinterpret_cast<long*>(&pGeoData->uiRefCount)) == 0)
            delete pGeoData;
    }

    CombinedGeoEntry* pEntry = pLoadedData->pCombinedGeoEntry;
    if (pEntry)
    {
        pLoadedData->pCombinedGeoEntry = 0;
        CombinedGeoEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_61;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(pEntry)))
        {
            const uint32_t& rPrev = pDB->Queues.uiCurQueue + 127;
            pDB->Queues.aQueues[rPrev & 127].Push(pEntry);
        }
    }

    pLoadedData->uiCombinedState = 0;
    TESObjectCELL_ForEachCombinedRef_lambda_30bdec80(this, EmptyFunctor());
}
}   // namespace ns_TESObjectCELL_DetachCombinedObjectArt

// @f4 0x1403b4c90
namespace ns_TESObjectCELL_SetRegionList {
// addr: 0x1403b4c90
// src: reasoned from region list ownership and TLS state save/restore

class TESRegionList {
public:
    virtual ~TESRegionList();
};

class ExtraDataList;

struct RegionOwner {
    char pad00[0x40];
    unsigned char flags;
    char pad41[7];
    ExtraDataList* extra;
};

extern __declspec(thread) unsigned int etMemContextS_2;
extern "C" TESRegionList* ExtraDataList_GetRegionList(ExtraDataList* list);
extern "C" void ExtraDataList_SetRegionList(ExtraDataList* list, TESRegionList* region);
extern "C" void TESRegionList_Clear(TESRegionList* region);

struct ScopeState { unsigned int saved; ScopeState() { saved = etMemContextS_2; etMemContextS_2 = 0x62; }
    ~ScopeState() { etMemContextS_2 = saved; } };

void TESObjectCELL_SetRegionList(RegionOwner* self, TESRegionList* list)
{
    ScopeState guard;
    if (!(self->flags & 1)) {
        TESRegionList* cur = ExtraDataList_GetRegionList(self->extra);
        if (cur != list) {
            if (cur) {
                TESRegionList_Clear(cur);
                delete cur;
            }
            ExtraDataList_SetRegionList(self->extra, list);
        }
    }
}
}   // namespace ns_TESObjectCELL_SetRegionList

// @f4 0x1403b5b00
namespace ns_TESObjectCELL_QueueReferences {
// src: PC_PDB_2019 0x1403b5b00
// src: ext/fnv_decomp/src/fallout_shared/tesobjectcell_decl_variant.cpp:32

class TESObjectCELL;
class TESObjectREFR;
class Actor;
class NiAVObject;
class TESBoundObject;
class TESWorldSpace;
struct ExtraDataList;
class QueuedReference;
class NiPoint3;
class TES;

enum IO_TASK_PRIORITY
{
};

extern TES* tes;
extern TESBoundObject* pRoomMarker_2;
extern TESBoundObject* pBoundMarker_2;
extern TESBoundObject* pPortalMarker;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        m_pObject = Acquire(arPtr.m_pObject);
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent = 0) : pCurrent(apCurrent) {}
    ~BSTArrayConstIterator() {}
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    bool operator!=(const BSTArrayConstIterator& arOther) const
    {
        return pCurrent != arOther.pCurrent;
    }
    bool operator!=(const T* apOther) const
    {
        return pCurrent != apOther;
    }
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent = 0) : BSTArrayConstIterator<T>(apCurrent) {}
    ~BSTArrayIterator() {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& arOther)
    {
        this->pCurrent = arOther.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    T* operator->() const { return const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator--()
    {
        --this->pCurrent;
        return *this;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> RBegin()
    {
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(&static_cast<T*>(data)[size - 1]);
    }

    T* REnd()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data) - 1;
    }
};

class TESObjectREFR : public TESForm
{
public:
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void InitHavok();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D() const;

    bool HasTemp3D();

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    Actor* AsActor()
    {
        return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0;
    }

    unsigned char pad20[8];
    long iRefCount;
    unsigned char pad2C[0x8c];
    TESObjectCELL* pParentCell;
    struct
    {
        unsigned char padC0[0x20];
        TESBoundObject* pObjectReference;
    } data;
    unsigned char padE8[0x18];
    ExtraDataList* spExtraList;
};

struct BSTObjectArenaScrapAllocBase
{
    void* pScrapHeap;
    BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Allocator = BSTObjectArenaScrapAlloc, unsigned int N = 32>
class BSTObjectArena : public Allocator
{
public:
    static const size_t BufferSizeC = sizeof(T) * N;

    struct Page
    {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    static char* PageEnd(Page* apPage)
    {
        return apPage->cBuffer + BufferSizeC;
    }

    static T* PageEndT(Page* apPage)
    {
        return reinterpret_cast<T*>(apPage->cBuffer + BufferSizeC);
    }

    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , pCurr(0)
        , pAvail(0)
        , pCurrAddPos(0)
        , pCurrHeadPos(0)
        , Size(0)
    {
    }

    ~BSTObjectArena();

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(static_cast<unsigned int>(sizeof(Page))));
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
            {
                pCurr = 0;
            }
            pCurrAddPos = pCurr->cBuffer;
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        void* pSlot = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        ++Size;
        return pSlot;
    }

    unsigned int Add(const T& arItem)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(arItem);
        return Size - 1;
    }

    struct Iterator
    {
        T* pCurrPos;
        Page* pCurrPage;

        Iterator(T* apPos, Page* apPage)
            : pCurrPos(apPos)
            , pCurrPage(apPage)
        {
        }

        Iterator(const Iterator& arOther)
            : pCurrPos(arOther.pCurrPos)
            , pCurrPage(arOther.pCurrPage)
        {
        }

        T& operator*() const { return *pCurrPos; }
        T* operator->() const { return pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
            }
            return *this;
        }

        bool operator!=(const Iterator& arOther) const
        {
            return pCurrPos != arOther.pCurrPos;
        }
    };

    Iterator Begin() const
    {
        return (pCurrHeadPos == pCurrAddPos)
            ? End()
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator End() const
    {
        T* pEnd = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pEnd >= PageEndT(pCurr))
        {
            if (pCurr->pNext)
                pEnd = reinterpret_cast<T*>(pCurr->pNext->cBuffer);
        }
        return Iterator(pEnd, 0);
    }

    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPoint);
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueuedRef, bool abFlag, NiAVObject* apObject);
};

namespace
{
    void QueueCellReference(TESObjectCELL* apCell, NiPointer<TESObjectREFR>& arspRef, IO_TASK_PRIORITY aPriority, bool aHighPriorityOnly);
}

class TESObjectCELL : public TESForm
{
public:
    void QueueReferences(bool abHighPriorityOnly);
    void QueueCombinedObjectArt();
    static bool CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);

    unsigned char pad20[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    unsigned char bAutoWaterLoaded;
    unsigned char bCellDetached;
    unsigned char pad47;
    ExtraDataList* spExtraList;
    unsigned char pad50[0x20];
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    unsigned char pad88[0x38];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
    void* pLoadedData;

private:
    void CellRefLockEnter();
};

void TESObjectCELL::QueueReferences(bool abHighPriorityOnly)
{
    CellRefLockEnter();

    BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 64> roomsToAttach;
    BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 64> refsToQueue;
    BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 64> actorsToQueue;

    BSTArrayIterator<NiPointer<TESObjectREFR> > iter = ReferencesA.RBegin();
    NiPointer<TESObjectREFR>* iterEnd = ReferencesA.REnd();
    for (; iter != iterEnd; --iter)
    {
        TESObjectREFR* pkRef = iter->m_pObject;
        if (!pkRef)
            continue;
        TESBoundObject* pObj = pkRef->data.pObjectReference;
        if (pObj == pRoomMarker_2 || pObj == pBoundMarker_2 || pObj == pPortalMarker)
        {
            roomsToAttach.Add(*iter);
        }
        else if (pkRef->AsActor())
        {
            actorsToQueue.Add(*iter);
        }
        else
        {
            refsToQueue.Add(*iter);
        }
    }

    for (NiPointer<TESObjectREFR>& spRef : roomsToAttach)
    {
        if (spRef->Get3D() && !spRef->HasTemp3D())
        {
            if (!CheckRefWants3D(this, spRef))
                spRef->Set3D(0, true);
        }
        else if (CheckRefWants3D(this, spRef))
        {
            tes->AttachModel(spRef, this, 0, false, 0);
        }
    }

    IO_TASK_PRIORITY epriority = tes->GetCellPriority(this, 0);

    for (NiPointer<TESObjectREFR>& spRef : actorsToQueue)
    {
        QueueCellReference(this, spRef, epriority, abHighPriorityOnly);
    }

    kSpinLock.Unlock();
    QueueCombinedObjectArt();

    for (NiPointer<TESObjectREFR>& spRef : refsToQueue)
    {
        QueueCellReference(this, spRef, epriority, abHighPriorityOnly);
    }
}
}   // namespace ns_TESObjectCELL_QueueReferences

// @f4 0x1403b6390
namespace ns_TESObjectCELL_IDecalRefFunctor_operator_call {
// addr: 0x1403b6390
// src: RTTI, PC_PDB_2019 0x1403b6390

struct BSHandleRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct NiPointer
{
    TESObjectREFR* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    operator TESObjectREFR*() const throw() { return m_pObject; }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** out) throw();

struct IDecalRefFunctor
{
    virtual void V00() throw();
    virtual int ProcessRef(TESObjectREFR* ref) throw();

    int TESObjectCELL_IDecalRefFunctor_operator_call(const uint32_t& ahRef);
};

int IDecalRefFunctor::TESObjectCELL_IDecalRefFunctor_operator_call(const uint32_t& ahRef)
{
    TESObjectREFR* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&ahRef, &ref);
    NiPointer spref;
    spref.m_pObject = ref;
    return ProcessRef(spref);
}
}   // namespace ns_TESObjectCELL_IDecalRefFunctor_operator_call

// @f4 0x1403b6850
namespace ns_TESObjectCELL_RemoveReference_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~Unknown_ContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown_HashMap {
    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
struct Unknown_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LOADED_CELL_DATA;

// A cell of the world.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    void RemoveReference(TESObjectREFR* apRef);
    void RemoveReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    void* fullNameVtable;
    void* strFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    Unknown_Array ReferencesA;
    void* spAutoWater;
    Unknown_HashMap WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

// Takes the handle's reference out of the cell.
// src: PC_PDB_2019 0x1403b6850
void TESObjectCELL::RemoveReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    Unknown_ContextScope scope(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    RemoveReference(spref);
}
}   // namespace ns_TESObjectCELL_RemoveReference_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x1403b8330
namespace ns_TESObjectCELL_RemoveObstaclesAndDoors {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct Global1458cf080 {
    uint8_t unk0[0x100d];
    uint8_t flag100d;
};

struct SubE0 {
    uint8_t unk0[0x1a];
    uint8_t type1a;
};

struct Item1403b8330 {
    virtual void vf0();
    uint8_t unk8[0x18];
    struct Ref {
        virtual void vf0();
        virtual void vf8();
        volatile long refCount;
        void DecRef() {
            long prev = _InterlockedExchangeAdd(&refCount, -1);
            if (((prev - 1) & 0x3ff) == 0) {
                vf8();
            }
        }
    } ref;
    uint8_t unk30[0xb0];
    SubE0* subE0;
    uint8_t unkE8[0x28];
    virtual bool vf110();
};

struct ItemBase1403b8330 {
    virtual void vf0();
    uint8_t unk8[0x18];
    struct Ref {
        virtual void vf0();
        virtual void vf8();
        volatile long refCount;
        void DecRef() {
            long prev = _InterlockedExchangeAdd(&refCount, -1);
            if (((prev - 1) & 0x3ff) == 0) {
                vf8();
            }
        }
    } ref;
    uint8_t unk30[0xb0];
    SubE0* subE0;

    bool Check110() {
        typedef bool (__fastcall *Fn)(ItemBase1403b8330*);
        void** vt = *(void***)this;
        return ((Fn)vt[0x110 / 8])(this);
    }
};

template <typename T>
struct Arr1403b8330 {
    T* data;
    uint32_t capacity;
    uint32_t unk;
    uint32_t size;
    uint32_t pad;
};

struct Self1403b8330 {
    uint8_t unk0[0x70];
    Arr1403b8330<ItemBase1403b8330*> arr;
    uint8_t unk88[0x38];
    BSSpinLock lock;
};

extern void* BSTSingletonSDMBase_pinstanceS_41;
extern Global1458cf080* BSTSingletonSDMBase_pinstanceS_17;
extern "C" void NavMeshObstacleManager_RemoveObstacleForReference(void* g, ItemBase1403b8330* item);
extern "C" void NavMeshObstacleManager_OnDoorRemove(void* g, ItemBase1403b8330* item);

void fun_1403b8330(Self1403b8330* self) {
    if (!BSTSingletonSDMBase_pinstanceS_41 || BSTSingletonSDMBase_pinstanceS_17->flag100d != 0) {
        return;
    }
    LockGuard guard(&self->lock);
    for (int64_t i = (int32_t)(self->arr.size - 1); i >= 0; --i) {
        ItemBase1403b8330* item = self->arr.data[i];
        if (item) {
            _InterlockedIncrement(&item->ref.refCount);
            if (item->Check110()) {
                NavMeshObstacleManager_RemoveObstacleForReference(BSTSingletonSDMBase_pinstanceS_41, item);
            }
            if (item->subE0->type1a == 0x20) {
                NavMeshObstacleManager_OnDoorRemove(BSTSingletonSDMBase_pinstanceS_41, item);
            }
            item->ref.DecRef();
        }
    }
}
}   // namespace ns_TESObjectCELL_RemoveObstaclesAndDoors

// @f4 0x1403b8440
namespace ns_TESObjectCELL_RegisterAllWaterRefs {
struct BSIntrusiveRefCounted {
    virtual void Unk0() throw();
    virtual void DeleteThis() throw();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct Item {
    void* unk00[4];
    BSIntrusiveRefCounted ref;
};

template <class T>
struct Ref {
    T* ptr;
    Ref(T* p) : ptr(p) {}
    ~Ref() {
        if (ptr) {
            ptr->ref.DecRef();
        }
    }
};

struct Node {
    void* unk00;
    Node* next;
};

struct Actor {
    uint8_t pad0[0xd0];
    uint8_t* process;
};

Node* TESObjectCELL_GetWaterRefList(Actor* actor) throw();
void BSReadWriteLock_LockForRead(BSSpinLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSSpinLock* lock) throw();
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(Node* node, Item** out) throw();
void TESObjectREFR_AddWaterRefToWaterSystem(Item* item) throw();

struct Guard {
    BSSpinLock* lock;
    Guard(BSSpinLock* l) : lock(l) {
        BSReadWriteLock_LockForRead(l);
    }
    ~Guard() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

void TESObjectCELL_RegisterAllWaterRefs(Actor* actor)
{
    uint8_t* process = actor->process;
    if (process) {
        Guard guard((BSSpinLock*)(process + 0x180));
        Node* node = TESObjectCELL_GetWaterRefList(actor);
        if (node) {
            do {
                Item* item = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(node, &item);
                Ref<Item> cur(item);
                if (cur.ptr) {
                    TESObjectREFR_AddWaterRefToWaterSystem(cur.ptr);
                }
                node = node->next;
            } while (node);
        }
    }
}
}   // namespace ns_TESObjectCELL_RegisterAllWaterRefs

// @f4 0x1403b8510
namespace ns_TESObjectCELL_UnregisterAllWaterRefs {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    // src: PC_PDB_2019 0x1401529b0 (TESForm::RemoveChange)
    virtual void RemoveChange(int aiChangeFlags);

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::RemoveWaterRefFromWaterSystem)
    void RemoveWaterRefFromWaterSystem();
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.
// src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};


// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown1403b8510HashMap {
    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
struct Unknown1403b8510Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The data a loaded cell keeps.  src: PC_PDB_2019 LOADED_CELL_DATA
struct LOADED_CELL_DATA {
    Unknown1403b8510HashMap EmittanceSourceRefMap;
    Unknown1403b8510HashMap EmittanceLightRefMap;
    Unknown1403b8510HashMap MultiboundRefMap;
    Unknown1403b8510HashMap RefMultiboundMap;
    Unknown1403b8510Array PreCombinedA;
    Unknown1403b8510Array AttachedTransitionCellA;
    Unknown1403b8510Array AnimatedRefA;
    Unknown1403b8510Array FlickeringLightA;
    Unknown1403b8510Array MovingRefs;
    Unknown1403b8510Array DecalRefsA;
    Unknown1403b8510Array SkyActorsA;
    Unknown1403b8510Array FlightAvoidAreasA;
    BSReadWriteLock kWaterLock;
};

// A cell of the world.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    // src: f4decomp_symbols.json (TESObjectCELL::GetWaterRefList)
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* GetWaterRefList();
    void UnregisterAllWaterRefs();

    void* fullNameVtable;
    void* strFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    Unknown1403b8510Array ReferencesA;
    void* spAutoWater;
    Unknown1403b8510HashMap WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

// Takes every water reference of the loaded cell out of the water system.
// src: PC_PDB_2019 0x1403b8510
void TESObjectCELL::UnregisterAllWaterRefs()
{
    if (pLoadedData) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pLoadedData->kWaterLock);
        BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* pNode = GetWaterRefList();
        while (pNode) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(pNode->m_item);
            if (spref) {
                spref->RemoveWaterRefFromWaterSystem();
            }
            pNode = pNode->m_pkNext;
        }
    }
}
}   // namespace ns_TESObjectCELL_UnregisterAllWaterRefs

// @f4 0x1403b8680
namespace ns_TESObjectCELL_PickRandomTeleportDoorInSpace {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    virtual ~TESForm();
};

class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetPersistentCell() const;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

typedef BSTArray<TESObjectREFR*, BSScrapArrayAllocator> TeleportDoorArray;

struct RandomTeleportDoorVisitor {
    TESForm* destination;
    TeleportDoorArray* matches;
};

// src: reasoned name; visits cell references with the destination and result array.
extern "C" uint32_t TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor(TESObjectCELL* cell, const RandomTeleportDoorVisitor& visitor);
// src: PC_PDB_2019 0x1403c4720; Locker::Lock receives the enclosing cell.
extern "C" void TESObjectCELL_CellRefLockEnter(TESObjectCELL* cell);

namespace BSRandom {
    int Int(int first, int last);
}

class TESObjectCELL : public TESForm {
public:
    static TESObjectREFR* PickRandomTeleportDoorInSpace(TESForm* source, TESForm* destination,
                                                       TESObjectREFR** lastDoor);

private:
    uint8_t precedingReferenceLock[0xb8];
    BSSpinLock referenceLock;
};

// src: PC_PDB_2019 0x1403b8680
TESObjectREFR* TESObjectCELL::PickRandomTeleportDoorInSpace(TESForm* source, TESForm* destination,
                                                           TESObjectREFR** lastDoor) {
    TESObjectREFR* choice = nullptr;
    if (source && destination && lastDoor && source != destination) {
        TeleportDoorArray matches;
        TESObjectCELL* interior = dynamic_cast<TESObjectCELL*>(source);
        TESObjectCELL* cell = nullptr;
        if (interior) {
            cell = interior;
        } else if (TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(source)) {
            if (world->GetPersistentCell()) {
                cell = world->GetPersistentCell();
            }
        }
        TESObjectCELL_CellRefLockEnter(cell);
        RandomTeleportDoorVisitor visitor = {destination, &matches};
        TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor(cell, visitor);
        cell->referenceLock.Unlock();
        if (matches.GetSize()) {
            choice = matches[BSRandom::Int(0, matches.GetSize())];
        }
    }
    return choice;
}
}   // namespace ns_TESObjectCELL_PickRandomTeleportDoorInSpace

// @f4 0x1403b88d0
namespace ns_TESObjectCELL_ResetSounds {
// src: PC_PDB_2019 0x1403b88d0

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;
};

// Only the low 10 bits of the count (mask 0x3FF) are references.
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;  // 0x08
    void* pUnknown10;  // 0x10
    void* pUnknown18;  // 0x18
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool ShouldPlaySound();
    void AttachSound(bool abPlay);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }
};

class TESObjectCELL {
public:
    virtual ~TESObjectCELL();

    void ResetSounds();

private:
    void CellRefLockEnter();
    void CellRefLockExit() { kSpinLock.Unlock(); }

public:

    void* pUnknown008;      // 0x008 (TESForm)
    void* pUnknown010;      // 0x010
    void* pUnknown018;      // 0x018
    void* pUnknown020;      // 0x020 (TESFullName)
    void* pUnknown028;      // 0x028
    BSSpinLock GrassCreateLock;  // 0x030
    BSSpinLock GrassTaskLock;    // 0x038
    void* pUnknown040;      // 0x040 (flags, state)
    void* spExtraList;      // 0x048
    void* pCellData;        // 0x050
    void* pCellLand;        // 0x058
    float fWaterHeight;     // 0x060
    void* pNavMeshes;       // 0x068
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;  // 0x070
    void* spAutoWater;      // 0x088
    void* pUnknown090[6];   // 0x090 (WaterSet)
    BSSpinLock kSpinLock;   // 0x0C0
};

// Re-attaches the sound of every reference in the cell, last to first, under the cell's reference lock.
void TESObjectCELL::ResetSounds() {
    CellRefLockEnter();
    for (int i = ReferencesA.size - 1; i >= 0; --i) {
        NiPointer<TESObjectREFR> spRef = ReferencesA[i];
        if (spRef) {
            spRef->AttachSound(spRef->ShouldPlaySound());
        }
    }
    CellRefLockExit();
}
}   // namespace ns_TESObjectCELL_ResetSounds

// @f4 0x1403b9210
namespace ns_TESObjectCELL_AddMapMarkersToList_TESObjectCELL {
extern __declspec(thread) int32_t etMemContextS_2; // current allocation context of this thread

// Sets the thread's allocation context for a scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(int32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~Unknown_ContextScope() { etMemContextS_2 = previous; }

    int32_t previous;
};


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown_Handle {
public:
    Unknown_Handle(const Unknown_Handle& arHandle) : iBits(arHandle.iBits) {}

    uint32_t iBits;
};

// A BSTArray of reference handles on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_Handle& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Handle));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<Unknown_Handle*>(data) + index) Unknown_Handle(item);
    }
};

class TESForm;
class MapMarkerData;

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0)
class TESObjectREFR {
public:
    MapMarkerData* GetMapMarkerData();
    // src: f4decomp_symbols.json (TESObjectREFR::GetHandle)
    Unknown_Handle GetHandle();

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown_RefPtr {
public:
    Unknown_RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~Unknown_RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    TESObjectREFR* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

    TESObjectREFR* m_pObject;
};

// The map marker static.
extern TESForm* pMapMarker_2;

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0)
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x1403c4720 (TESObjectCELL::CellRefLockEnter)
    void CellRefLockEnter();
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void AddMapMarkersToList(Unknown_Array& arOutArray);

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    BSSpinLock kSpinLock;
};

// Adds a handle to every map marker of the cell to arOutArray.  src: PC_PDB_2019 0x1403b9210
void TESObjectCELL::AddMapMarkersToList(Unknown_Array& arOutArray)
{
    Unknown_ContextScope kContext(0x60);
    CellRefLockEnter();
    for (int32_t i = ReferencesA.size - 1; i >= 0; --i) {
        TESObjectREFR* pRef = static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i];
        if (pRef) {
            Unknown_RefPtr spRef(pRef);
            if (pRef->pObjectReference == pMapMarker_2 && pRef->GetMapMarkerData()) {
                arOutArray.Add(pRef->GetHandle());
            }
        }
    }
    CellRefLockExit();
}
}   // namespace ns_TESObjectCELL_AddMapMarkersToList_TESObjectCELL

// @f4 0x1403b93a0
namespace ns_TESObjectCELL_AddMapMarkersToList_TESObjectCELL_2 {
extern __declspec(thread) int32_t etMemContextS_2; // current allocation context of this thread

// Sets the thread's allocation context for a scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(int32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~Unknown_ContextScope() { etMemContextS_2 = previous; }

    int32_t previous;
};

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown_Handle {
public:
    Unknown_Handle(const Unknown_Handle& arHandle) : iBits(arHandle.iBits) {}

    uint32_t iBits;
};

// A BSTArray of reference handles on the scrap heap.  src: PC_PDB_2019 BSScrapArray
class Unknown_ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_Handle& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown_Handle));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<Unknown_Handle*>(pBuffer) + index) Unknown_Handle(item);
    }
};

class TESForm;
class MapMarkerData;

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0)
class TESObjectREFR {
public:
    MapMarkerData* GetMapMarkerData();
    // src: f4decomp_symbols.json (TESObjectREFR::GetHandle)
    Unknown_Handle GetHandle();

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown_RefPtr {
public:
    Unknown_RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~Unknown_RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    TESObjectREFR* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

    TESObjectREFR* m_pObject;
};

// The map marker static.
extern TESForm* pMapMarker_2;

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0)
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x1403c4720 (TESObjectCELL::CellRefLockEnter)
    void CellRefLockEnter();
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void AddMapMarkersToList(Unknown_ScrapArray& arOutArray);

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    BSSpinLock kSpinLock;
};

// Adds a handle to every map marker of the cell to arOutArray.  src: PC_PDB_2019 0x1403b93a0
void TESObjectCELL::AddMapMarkersToList(Unknown_ScrapArray& arOutArray)
{
    Unknown_ContextScope kContext(0x60);
    CellRefLockEnter();
    for (int32_t i = ReferencesA.size - 1; i >= 0; --i) {
        TESObjectREFR* pRef = static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i];
        if (pRef) {
            Unknown_RefPtr spRef(pRef);
            if (pRef->pObjectReference == pMapMarker_2 && pRef->GetMapMarkerData()) {
                arOutArray.Add(pRef->GetHandle());
            }
        }
    }
    CellRefLockExit();
}
}   // namespace ns_TESObjectCELL_AddMapMarkersToList_TESObjectCELL_2

// @f4 0x1403b98c0
namespace ns_TESObjectCELL_UpdateTrees {
template <class T>
class NiPointer {
public:
    NiPointer(T* apObj = 0) : m_pObject(apObj) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const {
        return reinterpret_cast<const T*>(data)[auiIndex];
    }
    T& operator[](uint32_t auiIndex) {
        return reinterpret_cast<T*>(data)[auiIndex];
    }
};

class TESFullName : public BaseFormComponent {
public:
    const char* cFullName;
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    volatile long m_uiRefCount;
};

class NiUpdateData {
public:
    NiUpdateData(uint32_t afTime, void* apObj, uint64_t auiFlags, uint32_t auiTail)
        : fTime(afTime), pObject(apObj), uiFlags(auiFlags), uiTail(auiTail) {}
    uint32_t fTime;
    void* pObject;
    uint64_t uiFlags;
    uint32_t uiTail;
};

class NiAVObject {
public:
    void Update(NiUpdateData& arData);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vf074(); virtual void vf075(); virtual void vf076(); virtual void vf077();
    virtual void vf078(); virtual void vf079(); virtual void vf080(); virtual void vf081();
    virtual void vf082(); virtual void vf083(); virtual void vf084(); virtual void vf085();
    virtual void vf086(); virtual void vf087(); virtual void vf088(); virtual void vf089();
    virtual void vf090(); virtual void vf091(); virtual void vf092(); virtual void vf093();
    virtual void vf094(); virtual void vf095(); virtual void vf096(); virtual void vf097();
    virtual void vf098(); virtual void vf099(); virtual void vf100(); virtual void vf101();
    virtual void vf102(); virtual void vf103(); virtual void vf104(); virtual void vf105();
    virtual void vf106(); virtual void vf107(); virtual void vf108(); virtual void vf109();
    virtual void vf110(); virtual void vf111(); virtual void vf112(); virtual void vf113();
    virtual void vf114(); virtual void vf115(); virtual void vf116(); virtual void vf117();
    virtual void vf118(); virtual void vf119(); virtual void vf120(); virtual void vf121();
    virtual void vf122(); virtual void vf123(); virtual void vf124(); virtual void vf125();
    virtual void vf126(); virtual void vf127(); virtual void vf128(); virtual void vf129();
    virtual void vf130(); virtual void vf131(); virtual void vf132(); virtual void vf133();
    virtual void vf134(); virtual void vf135(); virtual void vf136(); virtual void vf137();
    virtual void vf138(); virtual void vf139();
    virtual NiAVObject* Get3D();

    bool HasTemp3D();
    void IncRefCount() { BSHandleRefObject::IncRefCount(); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }

    void* handleRefFields[22];
    TESForm* pObjectReference;
};

class TESObjectCELL : public TESForm, public TESFullName {
private:
    void CellRefLockEnter();

public:
    void UpdateTrees();

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    void* spAutoWater;
    uint64_t WaterSet[6];
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    void* pLoadedData;
    void* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

// src: PC_PDB_2019 0x1403b98c0
void TESObjectCELL::UpdateTrees() {
    CellRefLockEnter();
    for (int i = ReferencesA.QSize() - 1; i >= 0; --i) {
        const NiPointer<TESObjectREFR>& rRef = ReferencesA[i];
        if (rRef) {
            NiPointer<TESObjectREFR> spRef(rRef);
            if (!spRef->HasTemp3D() &&
                spRef->pObjectReference->cFormType == static_cast<ENUM_FORM_ID>(0x28)) {
                if (spRef->Get3D()) {
                    NiAVObject* p3D = spRef->Get3D();
                    NiUpdateData updatedata(0, 0, 0x200, 0);
                    p3D->Update(updatedata);
                }
            }
        }
    }
    kSpinLock.Unlock();
}
}   // namespace ns_TESObjectCELL_UpdateTrees

// @f4 0x1403b99d0
namespace ns_TESObjectCELL_AttachModels {
extern __declspec(thread) int32_t etMemContextS_2;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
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

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class NiCamera;

class NiAVObject;

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name, and slots this function does not use, are UnknownVirtual<offset>.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual bool IsWater() const;
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject;
class TESObjectCELL;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A kUnknown00;
    NiPoint3A kUnknown10;
    TESBoundObject* pUnknown20;   // the base object (compared with the three below)
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

// TESObjectREFR::IsLODWater
bool TESObjectREFR_IsProceduralWater(TESObjectREFR* apRef);

extern TESBoundObject* pRoomMarker_2;   // three base objects the first pass handles first (meaning unknown)
extern TESBoundObject* pBoundMarker_2;
extern TESBoundObject* pPortalMarker;

enum IO_TASK_PRIORITY
{
};

class ModelLoader
{
public:
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abUnknown);
};

extern ModelLoader* BSTSingletonSDMBase_pinstanceS_14;   // ModelLoader::pinstanceS

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abUnknown);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};

extern TES* tes_2;   // the TES singleton

class NavMesh;

class NavMeshArray
{
public:
    BSTArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> NavMeshes;
};

class DynamicNavmesh
{
public:
    void ApplyActivePrecutsToNavmesh(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& aspNavmesh);
};

extern DynamicNavmesh* BSTSingletonSDMBase_pinstanceS_55;   // DynamicNavmesh::pinstanceS

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;   // the lock taken around navmesh array walks

class TESObjectLAND
{
public:
    bool IsLoaded();
    void UpdateCullState();
};

class TESFullName
{
public:
    virtual ~TESFullName();
    void* pUnknown08;
};

namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

template <class T> struct BSTScatterTableTraits {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class T> struct BSTHashMapTraits {};
template <class T> struct BSTScatterTableEntry;

template <class T>
struct BSTScatterTableKernel : BSTScatterTableTraits<T>, BSTScatterTableDefaultHashPolicy<T> {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<T>* pTerminator;
};

template <class T>
struct BSTScatterTableBase : BSTScatterTableKernel<T> {
    BSTScatterTableHeapAllocator<T> allocator;
    BSTScatterTableEntry<T>* pTable;
};

template <class T>
struct BSTSet : BSTHashMapTraits<T>, BSTScatterTableBase<T> {};

class ExtraDataList;

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void AttachModels(bool abSetupMopp);

    NiNode* Load3D();
    void UpdateReferences3DandProcess();
    static bool CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);
    void AttachReference3D(TESObjectREFR* apRef, bool abUnknown1, bool abUnknown2);
    void QueueCombinedObjectArt();
    void QueueVisibilityData();
    void SetupCellHfCollision();
    void SetWaterObjectsDisabled(bool abDisabled);

private:
    void CellRefLockEnter();
    void CellRefLockLeave() { kSpinLock.Unlock(); }

public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> > WaterSet;
    BSSpinLock kSpinLock;
};

// src: PC_PDB_2019 0x1403b99d0
void TESObjectCELL::AttachModels(bool abSetupMopp)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(100), false, 0, 0);

    NiNode* p3D = Load3D();
    if (tes_2->IsCellLoaded(this, false)) {
        if (p3D) {
            NiUpdateData UpdateData;
            p3D->Update(UpdateData);
        }
        UpdateReferences3DandProcess();
    } else {
        CellRefLockEnter();
        IO_TASK_PRIORITY ePriority = tes_2->GetCellPriority(this, 0);
        // The first pass handles references to the three base objects above, the second pass all others.
        for (unsigned int uiPass = 0; uiPass < 2; ++uiPass) {
            for (int i = (int)ReferencesA.size - 1; i >= 0; --i) {
                TESObjectREFR* pRef = ReferencesA[i];
                if (pRef) {
                    NiPointer<TESObjectREFR> spRef(pRef);
                    TESBoundObject* pObject = spRef->data.pUnknown20;
                    bool bListedObject = pObject && (pObject == pRoomMarker_2 || pObject == pBoundMarker_2 || pObject == pPortalMarker);
                    if (uiPass == 0) {
                        if (!bListedObject)
                            continue;
                    } else if (uiPass == 1) {
                        if (bListedObject)
                            continue;
                    }
                    if (CheckRefWants3D(this, spRef)) {
                        spRef->UnknownVirtual5C0();
                        BSTSingletonSDMBase_pinstanceS_14->QueueReference(spRef, ePriority, false);
                        if (spRef->Get3D() && (!spRef->IsWater() || !TESObjectREFR_IsProceduralWater(spRef)))
                            AttachReference3D(spRef, false, false);
                    }
                }
            }
        }
        CellRefLockLeave();
    }

    QueueCombinedObjectArt();
    QueueVisibilityData();
    if (abSetupMopp)
        SetupCellHfCollision();

    NavMeshArray* pNavMeshArray = pNavMeshes;
    if (pNavMeshArray) {
        NavMeshArray_ArrayAccessLock.LockForRead();
        for (BSTArray<BSTSmartPointer<NavMesh> >::iterator it = pNavMeshArray->NavMeshes.begin(), itEnd = pNavMeshArray->NavMeshes.end(); it != itEnd; ++it)
            BSTSingletonSDMBase_pinstanceS_55->ApplyActivePrecutsToNavmesh(*it);
        NavMeshArray_ArrayAccessLock.UnlockRead();
    }

    cCellState = 8;
    if (pCellLand && pCellLand->IsLoaded())
        pCellLand->UpdateCullState();
    SetWaterObjectsDisabled(false);
}
}   // namespace ns_TESObjectCELL_AttachModels

// @f4 0x1403b9e00
namespace ns_TESObjectCELL_UpdateActivateParents {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x1404819b0
    bool UpdateChildActivates();
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

typedef BSSimpleList<BSPointerHandle<TESObjectREFR> > RefHandleList;

// src: PC_PDB_2019 0x1400b4530 (BSSimpleList<BSPointerHandle<TESObjectREFR> >::Remove)
void BSSimpleList_Remove(RefHandleList* apList, const BSPointerHandle<TESObjectREFR>& arItem,
                   void (*apFunc)(RefHandleList*, void*), void* apData);
// src: PC_PDB_2019 0x1400b4c40 (BSSimpleList<BSPointerHandle<TESObjectREFR> >::RemoveAll)
void BSSimpleList_RemoveAll(RefHandleList* apList, void (*apFunc)(RefHandleList*, void*), void* apData);

extern "C" char MemoryManager_Instance_cbuffer[];            // cbuffer: the storage of the heap
extern "C" unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence: 2 once the heap is set up

// src: PC_PDB_2019 0x141b0f450 (MemoryManager::UpdateInitState)
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// src: reasoned name (the heap, set up on first use)
inline MemoryManager& GetHeapManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 (UI)
// src: reasoned layout (the count of open menus that hold the game in menu mode at 1e0)
class UI
{
public:
    uint64_t unk00[0x1e0 / 8];              // 00
    uint32_t uiMenuModeCount;               // 1e0
};

extern "C" UI* BSTSingletonSDMBase_pinstanceS_26;               // pinstanceS: the UI singleton

// src: PC_PDB_2019 (LOADED_CELL_DATA)
// src: reasoned layout (the list of references whose activate children still have to be set up, at 198)
class LOADED_CELL_DATA
{
public:
    uint64_t unk00[0x198 / 8];              // 00
    RefHandleList ActivateParentList;       // 198
};

// src: PC_PDB_2019 (TESObjectCELL; 0xf0 bytes, the members up to the loaded data)
class TESObjectCELL : public TESForm
{
public:
    void UpdateActivateParents();

    void* fullNameVtbl;                     // 20  TESFullName (its virtual table pointer)
    void* fullName;                         // 28  TESFullName::strFullName
    BSSpinLock GrassCreateLock;             // 30
    BSSpinLock GrassTaskLock;               // 38
    uint16_t sCellFlags;                    // 40
    uint16_t sCellGameFlags;                // 42
    uint8_t cCellState;                     // 44
    bool bAutoWaterLoaded;                  // 45
    bool bCellDetached;                     // 46
    void* spExtraList;                      // 48  BSTSmartPointer<ExtraDataList>
    void* pCellData;                        // 50
    void* pCellLand;                        // 58  TESObjectLAND*
    float fWaterHeight;                     // 60
    void* pNavMeshes;                       // 68  NavMeshArray*
    // src: PC_PDB_2019 (ReferencesA: BSTArray<NiPointer<TESObjectREFR> >, 70 to 88)
    void* ReferencesData;                   // 70
    uint64_t ReferencesCapacity;            // 78
    uint64_t ReferencesSize;                // 80
    void* spAutoWater;                      // 88  BSTSmartPointer<BGSWaterCollisionManager::AutoWater>
    // src: PC_PDB_2019 (WaterSet: BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> >, 90 to c0)
    uint64_t WaterSet90;                    // 90
    uint64_t WaterSet98;                    // 98
    uint64_t WaterSetA0;                    // a0
    uint64_t WaterSetA8;                    // a8
    uint64_t WaterSetB0;                    // b0
    uint64_t WaterSetB8;                    // b8
    BSSpinLock kSpinLock;                   // c0
    void* pWorldSpace;                      // c8  TESWorldSpace*
    LOADED_CELL_DATA* pLoadedData;          // d0
};

// src: PC_PDB_2019 0x1403b9e00
// Sets up the activate children of the references waiting in the loaded cell's list and drops those that are done.
void TESObjectCELL::UpdateActivateParents()
{
    // Nothing to do for a cell that is not loaded, or while a menu holds the game.
    if (!pLoadedData || BSTSingletonSDMBase_pinstanceS_26->uiMenuModeCount > 0)
        return;

    RefHandleList* pPrev = 0;
    RefHandleList* pNode = &pLoadedData->ActivateParentList;
    while (pNode)
    {
        // An empty list is a head node without a handle and without a next node.
        if (!pNode->m_pkNext && !pNode->m_item.m_handle.m_handle)
            break;

        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer gives other registers their roles and 338 bytes instead of 344.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pNode->m_item));

        // A reference whose activate children are all set up leaves the list; a missing one stays for later.
        if (spref && !spref->UpdateChildActivates())
        {
            if (pPrev)
            {
                BSSimpleList_Remove(pPrev, pNode->m_item, 0, 0);
                pNode = pPrev->m_pkNext;
            }
            else
            {
                // Removing the head: the second node moves into the head and is freed.
                RefHandleList* pNext = pNode->m_pkNext;
                if (pNext)
                {
                    pNode->m_pkNext = pNext->m_pkNext;
                    pNode->m_item = pNext->m_item;
                    pNext->m_pkNext = 0;
                    BSSimpleList_RemoveAll(pNext, 0, 0);
                    GetHeapManager().Deallocate(pNext, false);
                }
                else
                {
                    pNode->m_item.m_handle.m_handle = 0;
                }
            }
        }
        else
        {
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        }
    }
}
}   // namespace ns_TESObjectCELL_UpdateActivateParents

// @f4 0x1403b9f60
namespace ns_TESObjectCELL_AssignPersistentRefsToCellsInWorld {
template <class T>
class NiPointer {
public:
    NiPointer(T* apObj = 0) : m_pObject(apObj) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const {
        return reinterpret_cast<const T*>(data)[auiIndex];
    }
    T& operator[](uint32_t auiIndex) {
        return reinterpret_cast<T*>(data)[auiIndex];
    }
};

class TESFullName : public BaseFormComponent {
public:
    const char* cFullName;
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    volatile long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void IncRefCount() { BSHandleRefObject::IncRefCount(); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }

    void* handleRefFields[20];
    NiPoint3 dataLocation;
    uint32_t pad_loc;
    TESForm* pObjectReference;
};

class TESWorldSpace;

class TESObjectCELL : public TESForm, public TESFullName {
private:
    void CellRefLockEnter();

public:
    void AssignPersistentRefsToCellsInWorld(TESWorldSpace* apWorld);
    void AddReference(TESObjectREFR* apReference, bool abNoLock);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    void* spAutoWater;
    uint64_t WaterSet[6];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
    void* pLoadedData;
    void* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetCellFromKey(uint32_t auiKey) const;
};

static inline int32_t FastFloor(float afVal) {
    float fInt = static_cast<float>(static_cast<int32_t>(afVal));
    return static_cast<int32_t>((afVal - fInt >= 0.0f) ? fInt : (fInt - 1.0f));
}

// src: PC_PDB_2019 0x1403b9f60
void TESObjectCELL::AssignPersistentRefsToCellsInWorld(TESWorldSpace* apWorld) {
    if (!apWorld || (iFormFlags & 0x400) == 0) {
        return;
    }
    CellRefLockEnter();
    for (int i = ReferencesA.QSize() - 1; i >= 0; --i) {
        TESObjectREFR* pRef = ReferencesA[i];
        if (pRef) {
            NiPointer<TESObjectREFR> spRef(pRef);
            int32_t iX = FastFloor(spRef->dataLocation.x) >> 12;
            int32_t iY = FastFloor(spRef->dataLocation.y) >> 12;
            uint32_t uiKey = static_cast<uint16_t>(iY) | (static_cast<int16_t>(iX) << 16);
            TESObjectCELL* pCell = apWorld->GetCellFromKey(uiKey);
            if (pCell) {
                pCell->AddReference(spRef, false);
            }
        }
    }
    kSpinLock.Unlock();
}
}   // namespace ns_TESObjectCELL_AssignPersistentRefsToCellsInWorld

// @f4 0x1403baab0
namespace ns_TESObjectCELL_BuildTeleportDoorList {
class TESObjectCELL;
extern __declspec(thread) uint32_t etMemContextS_2;
// src: PC_PDB_2019 0x1403c4720; Locker::Lock receives the enclosing cell.
extern "C" void TESObjectCELL_CellRefLockEnter(TESObjectCELL* cell);

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previous(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }

private:
    uint32_t previous;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    virtual ~TESForm();
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDoor() const { return formType == kDoor; }

private:
    enum { kDoor = 0x20 };
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};
extern TESBoundObject* pJailMarker_2;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) {
        T* object = other.ptr;
        if (object) {
            object->IncRefCount();
        }
        ptr = object;
    }
    ~NiPointer() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct BSExtraData;
class BaseExtraList {
public:
    bool HasExtra(unsigned char type) const;

private:
    BSExtraData* head;
    BSExtraData** tail;
    unsigned char* presence;
};

class ExtraDataList {
public:
    bool HasExtra(unsigned char type) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraDataLock);
        return extraData.HasExtra(type);
    }

private:
    uint64_t refCount;
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

struct OBJ_REFR {
    float angle[4];
    float location[4];
    TESBoundObject* objectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    const ExtraDataList* GetExtraList() const { return extraList; }

private:
    uint8_t referenceComponents[0x90];
    OBJ_REFR data;
    void* inventoryList;
    void* loadedData;
    void* referenceRuntime;
    ExtraDataList* extraList;
};

struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, unsigned ChunkSize>
class BSTObjectArena {
public:
    template <class Item>
    unsigned Add(Item item);
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class TESObjectCELL : public TESForm {
public:
    void BuildTeleportDoorList(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& doors);

private:
    uint8_t precedingReferences[0x50];
    BSTArray<NiPointer<TESObjectREFR> > references;
    uint8_t precedingReferenceLock[0x38];
    BSSpinLock referenceLock;
};

// src: PC_PDB_2019 0x1403baab0
void TESObjectCELL::BuildTeleportDoorList(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& doors) {
    const uint32_t cellMemoryContext = 0x64;
    const unsigned char teleportExtraType = 0x2b;
    ScopedMemoryContext memoryContext(cellMemoryContext);
    TESObjectCELL_CellRefLockEnter(this);
    for (int32_t index = references.GetSize() - 1; index >= 0; --index) {
        NiPointer<TESObjectREFR> reference = references[index];
        if (reference.get() && !reference->IsDeleted()) {
            TESBoundObject* base = reference->GetObjectReference();
            if (base->IsDoor() && base != pJailMarker_2 && reference->GetExtraList()->HasExtra(teleportExtraType)) {
                doors.Add(reference);
            }
        }
    }
    referenceLock.Unlock();
}
}   // namespace ns_TESObjectCELL_BuildTeleportDoorList

// @f4 0x1403bb660
namespace ns_TESObjectCELL_ChangeWorldSpace {
class ScrapHeap;
class TESObjectCELL;
class TESWorldSpace;
class TESForm;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    TESObjectCELL* GetPersistentCell() const;
    TESForm* GetStartingWorldOrCell();
};

// The base of every form.  src: PC_PDB_2019 (TESForm layout)
class TESForm {
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t ucPad1B;
    uint32_t uiPad1C;
};

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// BSTSmartPointer<ExtraDataList>.  src: PC_PDB_2019
class Unknown_ExtraListPtr {
public:
    ExtraDataList* operator->() const { return pObject; }

    ExtraDataList* pObject;
};

class Actor;

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, spExtraList at 0x100)
class TESObjectREFR : public TESForm {
public:
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual bool GetFullLODRef();

    Actor* AsActor();

    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* pLoadedData;
    void* pInventoryList;
    Unknown_ExtraListPtr spExtraList;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown_RefPtr {
public:
    Unknown_RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    Unknown_RefPtr(const Unknown_RefPtr& o) : m_pObject(o.m_pObject)
    {
        TESObjectREFR* p = o.m_pObject;
        if (p) {
            p->kRefObject.IncRefCount();
        }
        m_pObject = p;
    }
    ~Unknown_RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    operator TESObjectREFR*() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

// A BSScrapArray<NiPointer<TESObjectREFR> >.  src: PC_PDB_2019 BSScrapArray
class Unknown_RefArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_RefArray(uint32_t reserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, reserve, sizeof(Unknown_RefPtr));
    }
    ~Unknown_RefArray()
    {
        if (pBuffer) {
            Unknown_RefPtr* item = static_cast<Unknown_RefPtr*>(pBuffer);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~Unknown_RefPtr();
                ++item;
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    Unknown_RefPtr& operator[](uint32_t index) { return static_cast<Unknown_RefPtr*>(pBuffer)[index]; }
};

// src: PC_PDB_2019 TESWorldSpace
class TESWorldSpace {
public:
    TESObjectCELL* GetPersistentCell() const;
    void RemovePersistentRef(TESObjectREFR* apRef);
    void RemoveFromSky(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (UpdateUnlockedReferenceOwner)
void UpdateUnlockedReferenceOwner(void* apOwner, void* apRef);

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0, pWorldSpace at 0xc8)
class TESObjectCELL : public TESForm {
public:
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void ChangeWorldSpace(TESWorldSpace* apWorld);

    void* unk20;
    void* unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;

private:
    void CellRefLockEnter();
};

// Moves an exterior cell to another worldspace: the persistent references of the old worldspace's persistent cell
// leave the old worldspace, except those still shown in its sky, which are removed from the sky instead.
// src: PC_PDB_2019 0x1403bb660
void TESObjectCELL::ChangeWorldSpace(TESWorldSpace* apWorld)
{
    if (!(sCellFlags & 1)) {
        TESWorldSpace* pOldWorld = pWorldSpace;
        if (pOldWorld != apWorld) {
            bool bRemoveFromSky = (iFormFlags >> 13) & 1;
            pWorldSpace = apWorld;
            if (pOldWorld && apWorld) {
                Unknown_RefArray removeFromSkyArray(16);
                CellRefLockEnter();
                for (int32_t i = ReferencesA.size - 1; i >= 0; --i) {
                    TESObjectREFR* pRef = static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i];
                    if (pRef) {
                        Unknown_RefPtr spRef(pRef);
                        if (pRef->spExtraList->GetPersistentCell() == pOldWorld->GetPersistentCell()) {
                            if (bRemoveFromSky && !pRef->AsActor() && !pRef->GetFullLODRef() && pRef->spExtraList->GetStartingWorldOrCell() != reinterpret_cast<TESForm*>(apWorld)) {
                                Unknown_Functor functor;
                                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                                functor.allocator = &removeFromSkyArray;
                                uint32_t index = removeFromSkyArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), removeFromSkyArray.uiAllocSize, sizeof(Unknown_RefPtr));
                                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                                if (index != 0xffffffff) {
                                    Unknown_RefPtr* slot = &removeFromSkyArray[index];
                                    if (slot) {
                                        new (slot) Unknown_RefPtr(spRef);
                                    }
                                }
                            } else {
                                pOldWorld->RemovePersistentRef(pRef);
                                UpdateUnlockedReferenceOwner(pWorldSpace, pRef);
                            }
                        }
                    }
                }
                for (uint32_t i = 0; i < removeFromSkyArray.size; ++i) {
                    pOldWorld->RemoveFromSky(removeFromSkyArray[i]);
                }
                CellRefLockExit();
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_ChangeWorldSpace

// @f4 0x1403bbb30
namespace ns_TESObjectCELL_HandleExpiredReferences {
class Actor;
class BGSDestructibleObjectForm;
class BGSEncounterZone;
class BGSLocation;
class BGSSaveLoadGame;
class Calendar;
class DoorTeleportData;
class ExtraDataList;
class Hazard;
class Projectile;
class TES;
class TESDataHandler;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool operator==(const BSPointerHandle &h) const {
    return this->value == h.value;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T>
class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  NiPointer(const NiPointer &p) : ptr(p.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  explicit NiPointer(const ObjectRefHandle &aHandle);
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};

struct BGSChangeFlags {
  unsigned flags;
  BGSChangeFlags(unsigned f) : flags(f) {}
};

class ExtraDataList {
public:
  ObjectRefHandle GetAshPileRef();
};
extern unsigned ExtraDataList_GetDetachTime(ExtraDataList *self);
extern void ExtraDataList_SetDetachTime(ExtraDataList *self, unsigned aiTime);
extern bool ExtraDataList_HasExtra(const ExtraDataList *self, unsigned char acType);
extern bool ExtraDataList_HasAlias(const ExtraDataList *self);
extern TESModel *ExtraDataList_GetModelSwap(const ExtraDataList *self);
extern void ExtraDataList_RemoveSavedAnimation(ExtraDataList *self);
extern void ExtraDataList_RemoveSavedHavokData(ExtraDataList *self);
extern void ExtraDataList_RemoveReferenceHandle(ExtraDataList *self);

enum ENUM_FORM_ID { kFormMax = 0x7fffffff };
class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  char pad1b[5];
  ENUM_FORM_ID GetFormType() const {
    return static_cast<ENUM_FORM_ID>(cFormType);
  }
};

struct ReferenceMethods {
  const void *m000[40];
  void (*SetDelete)(TESObjectREFR *, bool);
  const void *m041[136];
  void (*SetActorCause)(TESObjectREFR *, void *);
  const void *m178[4];
  Projectile *(*AsProjectile)(TESObjectREFR *);
  const void *m183[9];
  bool (*IsDead)(const Actor *, bool);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
  TESForm *pBaseObject;
  char pade8[0xf8 - 0xe8];
  void *pLoadedData;
  ExtraDataList *spExtraList;
  ObjectRefHandle GetHandle();
  const ReferenceMethods *Methods() const {
    return *reinterpret_cast<const ReferenceMethods *const *>(this);
  }
  void SetDelete(bool abSet) { Methods()->SetDelete(this, abSet); }
  void ClearActorCause() { Methods()->SetActorCause(this, 0); }
  Projectile *AsProjectile() { return Methods()->AsProjectile(this); }
  bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
  bool GetFlagB() const { return (sInGameFormFlags >> 1) & 1; }
};
extern bool TESObjectREFR_GetQuestObject(const TESObjectREFR *self);
extern bool TESObjectREFR_HasQuestObject(const TESObjectREFR *self);
extern bool TESObjectREFR_HasAlias(const TESObjectREFR *self);
extern bool TESObjectREFR_HasAliasedObject(const TESObjectREFR *self);
extern Hazard *TESObjectREFR_IsHazard_TESObjectREFR(const TESObjectREFR *self);
extern void Hazard_HandleExpiredReference(Hazard *self);
extern bool TESObjectREFR_GetEditorDead(const TESObjectREFR *self);
extern bool TESObjectREFR_InitInventoryIfRequired(TESObjectREFR *self, bool abIgnoreContainerExtraData);
extern bool TESObjectREFR_GetRefRespawns(const TESObjectREFR *self);
extern bool TESObjectREFR_IsAshPile(const TESForm &arForm);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle,
                          TESObjectREFR *&apSmartPointerOut);
extern void TESObjectREFR_MarkAsDeleted(TESObjectREFR *self);
extern BGSDestructibleObjectForm *BGSDestructibleObjectForm_GetDestructionForm(TESForm *apForm);
extern void BGSDestructibleObjectForm_ApplyTerminalDamage(BGSDestructibleObjectForm *self,
                          TESObjectREFR *apRef);
extern void TESForm_SetResetDestruct(TESForm *self, bool abVal);
extern void TESForm_SetEmpty(TESForm *self, bool abVal);
extern BGSEncounterZone *TESObjectREFR_GetEncounterZone(const TESObjectREFR *self);
extern bool TESObjectREFR_GetOriginalOpenByDefaultState(TESObjectREFR *self);
extern bool BGSOpenCloseForm_SetOpenState(TESObjectREFR *apRef, bool abOpen, bool abSnap);
extern void Projectile_Reset(Projectile *self);
extern bool TESObjectREFR_GetRefPersists(const TESObjectREFR *self);
extern bool TESObjectREFR_IsPromoted(const TESObjectREFR *self);
extern void TESObjectREFR_MoveToStartingLocation(TESObjectREFR *self);
extern void TESObjectREFR_InitFromLeveledItemBase(TESObjectREFR *self);
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *self);
extern void TESObjectREFR_Lock(TESObjectREFR *self);
extern void TESObjectREFR_Events_SendReset(const NiPointer<TESObjectREFR> &ahObject);
static inline NiPointer<TESObjectREFR>
GetSmartPointer(const ObjectRefHandle &aHandle) {
  NiPointer<TESObjectREFR> spRef;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, spRef.ptr);
  return spRef;
}
template <class T>
inline NiPointer<T>::NiPointer(const ObjectRefHandle &aHandle) {
  TESObjectREFR *pRef = 0;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, pRef);
  ptr = static_cast<T *>(pRef);
}

class Actor : public TESObjectREFR {
public:
  char pad108[0x478 - 0x108];
  unsigned uiDeathTime;
  bool IsDead(bool abNotEssential) const {
    return Methods()->IsDead(this, abNotEssential);
  }
};
extern bool Actor_ShouldActorReset(Actor *self, unsigned auiCurrentTime,
                          bool abAllowHigh);
extern void Actor_HandleCorpseClear(Actor *self);
extern void Actor_HandleActorReset(Actor *self, bool abForce);

class BGSEncounterZone {
public:
  char pad00[0x38];
  unsigned uiDetachTime;
  unsigned uiAttachTime;
};
extern void BGSEncounterZone_SetAttachTime(BGSEncounterZone *self, unsigned aiVal);
extern bool BGSEncounterZone_ShouldReset(BGSEncounterZone *self);
extern bool BGSEncounterZone_ShouldCellRecalc(BGSEncounterZone *self, TESObjectCELL *apCell);

class BGSLocation {
public:
  char pad00[0x134];
  bool bCleared;
};

class BGSSaveLoadGame {
public:
  char pad00[0x360];
  unsigned uiFlags;
};
extern bool BGSSaveLoadGame_GetChange(const BGSSaveLoadGame *self, TESForm *apForm,
                          BGSChangeFlags aiChanges);
extern void BGSSaveLoadGame_ClearSubBuffersForForm(BGSSaveLoadGame *self, TESForm *apForm);
extern void BGSSaveLoadGame_QueueMoveToEditorLocation(BGSSaveLoadGame *self, TESObjectREFR &arRef);
extern unsigned Calendar_GetHoursPassed(const Calendar *self);
extern bool TESDataHandler_IsFormIDCreated(TESDataHandler *self, unsigned aiFormID);
extern bool TES_IsCellLoaded(TES *self, TESObjectCELL *apCell,
                          bool abIgnorebuffered);

extern Calendar *BSTSingletonSDMBase_pinstanceS_34;
extern BGSSaveLoadGame *pSaveLoadGame_2;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;
extern BGSEncounterZone *BGSEncounterZone_pNoZone;
extern TES *tes_2;
extern unsigned TESObjectCELL_iHoursToClearCorpses_uValue_str;

class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
extern void BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_dtor(void *self);
template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0),
        size(0) {}
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    T *v = endValue;
    if (tail && v >= tail->values + N && tail->next)
      v = tail->next->values;
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end()
                                  : Iterator(head ? firstValue : 0, head);
  }
  __forceinline T *AddSlot() {
    if (!tail || endValue == tail->values + N) {
      Page *page = free;
      if (page)
        free = page->next;
      else
        page = static_cast<Page *>(this->Allocate(sizeof(Page)));
      if (page) {
        page->next = 0;
        *next = page;
        next = &page->next;
        tail = page;
      } else {
        page = 0;
        tail = 0;
      }
      endValue = reinterpret_cast<T *>(page);
      if (!firstValue)
        firstValue = endValue;
    }
    T *slot = endValue++;
    ++size;
    return slot;
  }
  template <class U> __forceinline void push_back(const U &value) {
    T *slot = AddSlot();
    if (slot)
      new (slot) T(value);
  }
};

struct LOADED_CELL_DATA {
  char pad00[0x1f0];
  BGSEncounterZone *pEncounterZone;
};

struct CellMethods {
  const void *m00[14];
  void (*AddChange)(TESObjectCELL *, unsigned);
};

extern BGSEncounterZone *TESObjectCELL_CalculateEncounterZone(const TESObjectCELL *self);
extern BGSLocation *TESObjectCELL_GetLocation(TESObjectCELL *self);
extern bool TESObjectCELL_CheckShouldReset(unsigned auiCurrentTime, unsigned auiLastSeenTime,
                          bool abCleared);
extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL *self);
extern void TESObjectCELL_SetDetachTime_u_int_bool(TESObjectCELL *self, unsigned aiTime, bool abForce);

struct RefInitFunctor;
extern void lambda_a53cbaf1_operator_call(const RefInitFunctor *self, TESObjectREFR *apRef);
struct RefInitFunctor {
  unsigned uiCurrentTime;
  RefInitFunctor(unsigned auiCurrentTime) : uiCurrentTime(auiCurrentTime) {}
  void operator()(TESObjectREFR *apRef) const { lambda_a53cbaf1_operator_call(this, apRef); }
};

class TESObjectCELL : public TESForm {
public:
  char pad20[0x48 - 0x20];
  ExtraDataList *spExtraList;
  char pad50[0x70 - 0x50];
  BSTArrayHeapAllocator ReferencesAAlloc;
  BSTArrayBase ReferencesABase;
  char pad84[0xc0 - 0x84];
  BSSpinLock kSpinLock;
  void *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
  BGSEncounterZone *GetEncounterZone() const {
    return pLoadedData ? pLoadedData->pEncounterZone : TESObjectCELL_CalculateEncounterZone(this);
  }
  TESObjectREFR *GetReference(int i) const {
    return static_cast<TESObjectREFR **>(ReferencesAAlloc.data)[i];
  }
  void AddChange(unsigned aiFlags) {
    (*reinterpret_cast<const CellMethods *const *>(this))->AddChange(this, aiFlags);
  }
  void HandleExpiredReferences();
};

static inline bool IsAshPileOf(const ObjectRefHandle &ahRef,
                               ExtraDataList *apExtraList) {
  return apExtraList->GetAshPileRef() == ahRef;
}
static inline bool HasChange(TESObjectREFR *apRef, unsigned aiFlag) {
  return BGSSaveLoadGame_GetChange(pSaveLoadGame_2, apRef, aiFlag);
}
static inline bool IsLeveledBase(const TESForm *apBase) {
  switch (apBase->GetFormType()) {
  case 0x1f:
  case 0x2a:
  case 0x2d:
    return true;
  }
  return false;
}

// src: PC_PDB_2019 0x1403bbb30
void TESObjectCELL::HandleExpiredReferences() {
  unsigned uiCurrentTime = Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_34);
  BSTObjectArena<NiPointer<Actor>, BSTObjectArenaScrapAlloc, 64>
      editordeadresetA;
  bool bSaving = (pSaveLoadGame_2->uiFlags >> 1) & 1;
  RefInitFunctor dorefinit(uiCurrentTime);
  bool bNeverAttached = false;
  unsigned uiDetachTime = ExtraDataList_GetDetachTime(spExtraList);
  if (uiDetachTime != 0 && !bSaving) {
    BGSEncounterZone *pZone = GetEncounterZone();
    if (pZone && pZone->uiAttachTime < uiCurrentTime)
      BGSEncounterZone_SetAttachTime(pZone, uiCurrentTime);
    bool bCellReset;
    bool bZoneReset;
    if (uiDetachTime == 0xffffffff || (pZone && pZone->uiDetachTime == 0xffffffff)) {
      bZoneReset = true;
      bNeverAttached = true;
      bCellReset = true;
    } else {
      BGSLocation *pLocation = TESObjectCELL_GetLocation(this);
      bCellReset = TESObjectCELL_CheckShouldReset(uiCurrentTime, uiDetachTime,
                                 pLocation ? pLocation->bCleared : false);
      if (pZone) {
        if (BGSEncounterZone_ShouldReset(pZone))
          bZoneReset = BGSEncounterZone_ShouldCellRecalc(pZone, this);
        else
          bZoneReset = false;
      } else
        bZoneReset = bCellReset;
    }
    TESObjectCELL_CellRefLockEnter(this);
    for (int i = ReferencesABase.size - 1; i >= 0; --i) {
      TESObjectREFR *pRef = GetReference(i);
      NiPointer<TESObjectREFR> spRef(pRef);
      if (pRef) {
        if (bNeverAttached && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_17, pRef->iFormID)) {
          if (!TESObjectREFR_GetQuestObject(pRef) && !TESObjectREFR_HasQuestObject(pRef) &&
              !TESObjectREFR_HasAlias(pRef) && !TESObjectREFR_HasAliasedObject(pRef))
            pRef->SetDelete(true);
        } else if (!HasChange(pRef, 0x20) && !HasChange(pRef, 0x80) &&
                   (IsLeveledBase(pRef->pBaseObject) ||
                    ExtraDataList_HasExtra(pRef->spExtraList, 0x90))) {
          dorefinit(pRef);
        } else {
          bool bSendReset = false;
          Actor *pActor = pRef->cFormType == 0x41
                              ? static_cast<Actor *>(pRef)
                              : 0;
          Hazard *pHazard = TESObjectREFR_IsHazard_TESObjectREFR(pRef);
          if (pHazard)
            Hazard_HandleExpiredReference(pHazard);
          if (pActor) {
            if (Actor_ShouldActorReset(pActor, uiCurrentTime, true) ||
                (bNeverAttached && uiCurrentTime != pActor->uiDeathTime)) {
              TESObjectREFR_InitInventoryIfRequired(pActor, false);
              Actor_HandleActorReset(pActor, false);
              if (TESObjectREFR_GetRefRespawns(pActor))
                bSendReset = true;
            } else if (pActor->IsDead(false) &&
                       uiCurrentTime - pActor->uiDeathTime > TESObjectCELL_iHoursToClearCorpses_uValue_str) {
              if (!TESObjectREFR_GetEditorDead(pActor))
                Actor_HandleCorpseClear(pActor);
              else
                editordeadresetA.push_back(pActor);
            }
          } else {
            if (TESObjectREFR_IsAshPile(*pRef)) {
              NiPointer<TESObjectREFR> spashpileactor(
                  pRef->spExtraList->GetAshPileRef());
              if (!spashpileactor ||
                  ((spashpileactor->IsDeleted() ||
                    !IsAshPileOf(pRef->GetHandle(),
                                 spashpileactor->spExtraList)) &&
                   !ExtraDataList_HasAlias(spashpileactor->spExtraList) &&
                   !TESObjectREFR_HasAliasedObject(spashpileactor)))
                TESObjectREFR_MarkAsDeleted(pRef);
            }
            if (bCellReset && ((pRef->iFormFlags >> 24) & 1)) {
              BGSDestructibleObjectForm *pDestructible =
                  BGSDestructibleObjectForm_GetDestructionForm(pRef->pBaseObject);
              if (pDestructible)
                BGSDestructibleObjectForm_ApplyTerminalDamage(pDestructible, pRef);
              if (ExtraDataList_GetModelSwap(pRef->spExtraList))
                TESForm_SetResetDestruct(pRef, true);
            }
            BGSEncounterZone *pRefZone = TESObjectREFR_GetEncounterZone(pRef);
            if (pRefZone && pRefZone == BGSEncounterZone_pNoZone)
              pRefZone = 0;
            if (pRefZone != pZone) {
              if (pRefZone && !BGSEncounterZone_ShouldReset(pRefZone))
                continue;
            } else if (!bZoneReset)
              continue;
            if (TESObjectREFR_GetRefRespawns(pRef)) {
              BGSSaveLoadGame_ClearSubBuffersForForm(pSaveLoadGame_2, pRef);
              ExtraDataList_RemoveSavedAnimation(pRef->spExtraList);
              ExtraDataList_RemoveSavedHavokData(pRef->spExtraList);
              BGSOpenCloseForm_SetOpenState(pRef, TESObjectREFR_GetOriginalOpenByDefaultState(pRef), true);
              Projectile *pProjectile = pRef->AsProjectile();
              if (pProjectile)
                Projectile_Reset(pProjectile);
              switch (pRef->pBaseObject->GetFormType()) {
              case 0x1f:
                pRef->ClearActorCause();
                if (pRef->pLoadedData)
                  TESObjectREFR_Lock(pRef);
                break;
              case 0x20:
                if (!TESObjectREFR_GetTeleport(pRef))
                  TESObjectREFR_Lock(pRef);
                break;
              case 0x28:
              case 0x29:
                TESForm_SetEmpty(pRef, false);
                break;
              case 0x37:
                TESObjectREFR_Lock(pRef);
                break;
              default:
                if (!TESObjectREFR_GetRefPersists(pRef) ||
                    (pRef->GetFlagB() &&
                     !TESObjectREFR_IsPromoted(pRef))) {
                  pRef->SetDelete(false);
                  ExtraDataList_RemoveReferenceHandle(pRef->spExtraList);
                  TESObjectREFR_MoveToStartingLocation(pRef);
                  TESObjectREFR_InitFromLeveledItemBase(pRef);
                }
                break;
              }
              bSendReset = true;
            }
          }
          if (bSendReset) {
            TESObjectREFR_Events_SendReset(GetSmartPointer(pRef->GetHandle()));
          }
        }
      }
    }
    kSpinLock.Unlock();
    if (TES_IsCellLoaded(tes_2, this, true)) {
      ExtraDataList_SetDetachTime(spExtraList, 0);
      AddChange(0x70000000);
    } else {
      TESObjectCELL_SetDetachTime_u_int_bool(this, Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_34), false);
    }
  } else {
    TESObjectCELL_CellRefLockEnter(this);
    for (int i = ReferencesABase.size - 1; i >= 0; --i) {
      TESObjectREFR *pRef = GetReference(i);
      NiPointer<TESObjectREFR> spRef(pRef);
      if (pRef) {
        if (!bSaving || (!HasChange(pRef, 0x20) && !HasChange(pRef, 0x80)))
          dorefinit(pRef);
      }
    }
    kSpinLock.Unlock();
  }
  for (BSTObjectArena<NiPointer<Actor>, BSTObjectArenaScrapAlloc,
                      64>::Iterator it = editordeadresetA.begin(),
                                    last = editordeadresetA.end();
       it.value != last.value; it.advance()) {
    Actor *pActor = it.value->ptr;
    NiPointer<Actor> spActor(pActor);
    BGSSaveLoadGame_QueueMoveToEditorLocation(pSaveLoadGame_2, *pActor);
  }
  BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_dtor(&editordeadresetA);
}
}   // namespace ns_TESObjectCELL_HandleExpiredReferences

// @f4 0x1403bcfc0
namespace ns_TESObjectCELL_ClearPreCalcedData {
// src: PC_PDB_2019 0x1403bcfc0
// Shared/TESForms/World/TESObjectCELL.cpp
// Drops the precalculated combined references and clears the calculation dates.

class TESObjectLAND;
class NavMeshArray;
class TESWorldSpace;
class LOADED_CELL_DATA;
class BGSLightingTemplate;

class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aType);
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

class ExtraDataList
{
public:
    uint64_t unk00;           // +0x00
    BaseExtraList extraList;  // +0x08
    uint64_t unk10;           // +0x10
    uint64_t unk18;           // +0x18
    BSReadWriteLock lock;     // +0x20
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

struct BSTArrayOfReferences
{
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
};

struct WaterSetStorage
{
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
};

class TESForm
{
public:
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
    uint64_t unk18;  // +0x18
};

class TESFullName
{
public:
    uint64_t unk00;  // +0x00
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void ReAddCombinedObjectRefs();
    void ClearPreCalcedData();

    uint64_t unk28;                         // +0x28
    BSSpinLock GrassCreateLock;             // +0x30
    BSSpinLock GrassTaskLock;               // +0x38
    unsigned short sCellFlags;              // +0x40
    unsigned short sCellGameFlags;          // +0x42
    unsigned char cCellState;               // +0x44
    bool bAutoWaterLoaded;                  // +0x45
    bool bCellDetached;                     // +0x46
    ExtraDataList* spExtraList;             // +0x48
    void* pCellData;                        // +0x50
    TESObjectLAND* pCellLand;               // +0x58
    float fWaterHeight;                     // +0x60
    NavMeshArray* pNavMeshes;               // +0x68
    BSTArrayOfReferences ReferencesA;       // +0x70
    uint64_t spAutoWater;                   // +0x88
    WaterSetStorage WaterSet;               // +0x90
    BSSpinLock kSpinLock;                   // +0xC0
    TESWorldSpace* pWorldSpace;             // +0xC8
    LOADED_CELL_DATA* pLoadedData;          // +0xD0
    BGSLightingTemplate* pLightingTemplate; // +0xD8
    uint64_t hVisibilityData;               // +0xE0
    unsigned int RootVisibilityCellID;      // +0xE8
    unsigned short usVisCalcDate;           // +0xEC
    unsigned short usPreCombineDate;        // +0xEE
};

extern bool bAllowPluginPreCalcDataWipe_uValue_str;

void TESObjectCELL::ClearPreCalcedData()
{
    if (bAllowPluginPreCalcDataWipe_uValue_str)
    {
        ReAddCombinedObjectRefs();

        ExtraDataList* pExtraList = spExtraList;
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(pExtraList->lock);
            pExtraList->extraList.RemoveExtra(0xC5);
        }

        usVisCalcDate = 0;
        usPreCombineDate = 0;
    }
}
}   // namespace ns_TESObjectCELL_ClearPreCalcedData

// @f4 0x1403bd370
namespace ns_TESObjectCELL_CreateLootBagAtRef {
extern __declspec(thread) uint32_t etMemContextS_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryContext {
public:
    explicit MemoryContext(uint32_t context) : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    void Restore() const { etMemContextS_2 = previous; }

private:
    uint32_t previous;
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class TESObjectCELL;
class TESBoundObject;
class TESObjectREFR;

struct TESObjectREFRVTable {
    void (*precedingMethods[0xaa])();
    void (*SetObjectReference)(TESObjectREFR*, TESBoundObject*);
};

class TESObjectREFR {
public:
    TESObjectREFR();
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton()->Allocate(size, 16, true);
    }

    static void operator delete(void* memory) throw()
    {
        MemoryManager::GetSingleton()->Deallocate(memory, true);
    }

    void SetLocationOnReference(const NiPoint3& location);

    void SetObjectReference(TESBoundObject* baseObject)
    {
        methods->SetObjectReference(this, baseObject);
    }

    TESObjectCELL* GetParentCell() const { return parentCell; }
    const NiPoint3& GetPosition() const { return location; }

private:
    const TESObjectREFRVTable* methods;
    char precedingParentCell[0xb0];
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    uint32_t placementFlags;
    NiPoint3 location;
    char followingLocation[0x34];
};

class TESObjectCELL {
public:
    TESObjectREFR* CreateLootBagAtRef(TESObjectREFR* reference);
    void DetermineCOCPlacement(NiPoint3& location, NiPoint3& rotation);
    void FillLootBag(TESObjectREFR* reference);
    void AddReference(TESObjectREFR* reference, bool persistent);
};

extern TESBoundObject* pDefLootBag;

// src: PC_PDB_2019 0x1403bd370
TESObjectREFR* TESObjectCELL::CreateLootBagAtRef(TESObjectREFR* reference)
{
    MemoryContext memoryContext(0x67);
    NiPoint3 location;
    if (reference && reference->GetParentCell() == this) {
        const NiPoint3& position = reference->GetPosition();
        location.x = position.x;
        location.y = position.y;
        location.z = position.z;
    } else {
        NiPoint3 rotation;
        DetermineCOCPlacement(location, rotation);
    }

    TESObjectREFR* lootBag = new TESObjectREFR;
    lootBag->SetLocationOnReference(location);
    lootBag->SetObjectReference(pDefLootBag);
    FillLootBag(lootBag);
    AddReference(lootBag, false);
    memoryContext.Restore();
    return lootBag;
}
}   // namespace ns_TESObjectCELL_CreateLootBagAtRef

// @f4 0x1403bd6a0
namespace ns_TESObjectCELL_LoadAllTempData {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
class BGSEncounterZone;
class BGSLargeRefData;
class BGSLocation;
class BSReadWriteLock;
class BaseExtraList;
class ExtraDataList;
class IOManager;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;
extern class TESFile *TESForm_GetFile(TESForm const *self, int aiIndex);
extern bool TESFile_GetMaster(TESFile const *self);
extern void IOManager_Pause(IOManager *self);
extern class TESFile *TESFile_GetThreadSafeFile(TESFile *self, unsigned int auiBufferSize);
extern bool TESFile_GetOptimizedFile(TESFile const *self);
extern unsigned int TESObjectCELL_GetTempDataOffset(TESObjectCELL *self, class TESFile *apFile);
extern bool TESFile_SetOffset(TESFile *self, unsigned int newoffset);
extern bool TESFile_FindForm(TESFile *self, class TESForm *apForm);
extern bool TESObjectCELL_LoadTempDataFromFile(TESObjectCELL *self, class TESFile *apFile);
extern void TESForm_InitItem(TESForm *self);
extern void TESObjectCELL_HandleExpiredReferences(TESObjectCELL *self);
extern void IOManager_Resume(IOManager *self);
extern void TESObjectCELL_ReAddCombinedObjectRefs(TESObjectCELL *self);
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern bool BaseExtraList_RemoveExtra_u_char(BaseExtraList *self, unsigned char acType);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);
extern class BGSEncounterZone *TESObjectCELL_CalculateEncounterZone(TESObjectCELL const *self);
extern class BGSLocation *ExtraDataList_GetLocation(ExtraDataList const *self);
extern class BGSLocation *TESWorldSpace_GetLocation(TESWorldSpace const *self);
extern void BGSLocation_LoadLocation(BGSLocation *self);
extern void BGSLargeRefData_PromoteLargeRefsForCell(BGSLargeRefData *self, class TESObjectCELL *apCell);

struct SourceFiles {
  TESFile **files;
  unsigned count;
};
class TESForm {
public:
  void *vtable;
  SourceFiles *sourceFiles;
  unsigned formFlags;
  char formData[12];
  bool GetFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
};
class IOManager {
public:
  char queues[0x1420];
  unsigned ioThread;
};
extern IOManager *pIOManager_2;
extern bool bAllowPluginPreCalcDataWipe_uValue_str;
class BSReadWriteLock {
  unsigned state[2];
};
class BaseExtraList {
  char nodes[0x18];
};
class ExtraDataList {
public:
  void *base;
  BaseExtraList list;
  BSReadWriteLock lock;
};
class BGSEncounterZone {
public:
  char formAndOwner[0x28];
  BGSLocation *location;
};
extern BGSEncounterZone *BGSEncounterZone_pNoZone;
class TESWorldSpace {
public:
  char worldData[0x258];
  char largeRefs;
};
struct LoadedCellData {
  char objects[0x1f0];
  BGSEncounterZone *zone;
};
struct WriteGuard {
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock *l) : lock(l) { BSReadWriteLock_LockForWrite(l); }
  ~WriteGuard() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class TESObjectCELL : public TESForm {
  char componentState[0x40 - sizeof(TESForm)];
  unsigned short sCellFlags;
  char cellState[6];
  ExtraDataList *spExtraList;
  char references[0xc8 - 0x50];
  TESWorldSpace *pWorldSpace;
  LoadedCellData *pLoadedData;
  char visibility[0xec - 0xd8];
  unsigned short usVisCalcDate, usPreCombineDate;

public:
  bool LoadAllTempData();
};
// src: PC_PDB_2019 0x1403bd6a0
bool TESObjectCELL::LoadAllTempData() {
  if (sCellFlags & 0x10)
    return true;
  bool success = true;
  bool rebuild = TESForm_GetFile(this, -1) &&
                 !TESFile_GetMaster(TESForm_GetFile(this, -1)) && !usPreCombineDate;
  IOManager *io = pIOManager_2;
  bool paused;
  if (GetCurrentThreadId() != io->ioThread) {
    IOManager_Pause(io);
    paused = true;
  } else
    paused = false;
  unsigned count = sourceFiles ? sourceFiles->count : 0;
  for (unsigned i = 0; i < count; i++) {
    TESFile *file = TESFile_GetThreadSafeFile(TESForm_GetFile(this, i), 0x4000);
    if (file && TESFile_GetMaster(file)) {
      unsigned offset = TESFile_GetOptimizedFile(file) ? TESObjectCELL_GetTempDataOffset(this, file) : 0;
      bool found =
          offset ? TESFile_SetOffset(file, offset) : TESFile_FindForm(file, this);
      if (found) {
        if (!TESObjectCELL_LoadTempDataFromFile(this, file))
          success = false;
      } else
        success = false;
    }
  }
  sCellFlags |= 0x10;
  TESForm_InitItem(this);
  TESObjectCELL_HandleExpiredReferences(this);
  if (paused)
    IOManager_Resume(pIOManager_2);
  if (rebuild && bAllowPluginPreCalcDataWipe_uValue_str) {
    TESObjectCELL_ReAddCombinedObjectRefs(this);
    {
      ExtraDataList *extra = spExtraList;
      WriteGuard guard(&extra->lock);
      BaseExtraList_RemoveExtra_u_char(&extra->list, 0xc5);
    }
    usVisCalcDate = usPreCombineDate = 0;
  }
  if (!GetFlag(13)) {
    BGSEncounterZone *zone =
        pLoadedData ? pLoadedData->zone : TESObjectCELL_CalculateEncounterZone(this);
    BGSLocation *location = zone && zone != BGSEncounterZone_pNoZone ? zone->location : 0;
    if (!location) {
      location = ExtraDataList_GetLocation(spExtraList);
      if (!location && !(sCellFlags & 1) && pWorldSpace)
        location = TESWorldSpace_GetLocation(pWorldSpace);
    }
    if (location)
      BGSLocation_LoadLocation(location);
    if (!(sCellFlags & 1) && pWorldSpace)
      BGSLargeRefData_PromoteLargeRefsForCell(
          reinterpret_cast<BGSLargeRefData *>(&pWorldSpace->largeRefs), this);
  }
  return success;
}
}   // namespace ns_TESObjectCELL_LoadAllTempData

// @f4 0x1403bea10
namespace ns_TESObjectCELL_RenderTestCell {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

class NiPoint4 {
public:
    float x, y, z, w;

    NiPoint4& operator=(const NiPoint4& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};

class NiMatrix3 {
public:
    NiPoint4 entry[3];

    NiMatrix3(const NiMatrix3& other) { *this = other; }

    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int row = 0; row < 3; ++row) {
            entry[row] = other.entry[row];
        }
        return *this;
    }
};

class NiUpdateData;

class NiAVObject {
    unsigned char objectState[0x30];

public:
    void Update(NiUpdateData& update);

    NiMatrix3 localRotate;
    NiPoint3 localTranslate;

    const NiMatrix3& GetLocalRotate() const { return localRotate; }
    const NiPoint3& GetLocalTranslate() const { return localTranslate; }

    void SetLocalRotate(const NiMatrix3& rotation) { localRotate = rotation; }
    void SetLocalTranslate(const NiPoint3& translation) { localTranslate = translation; }
};

class NiCamera : public NiAVObject {};

struct NiChildArray {
    NiAVObject* GetFirst() const
    {
        if (size <= 0) {
            return nullptr;
        }
        return data[0];
    }

    const void* vtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growBy;
};

class NiNode {
    unsigned char nodeState[0x120];
    NiChildArray children;

public:
    NiCamera* GetCamera() const { return static_cast<NiCamera*>(children.GetFirst()); }
};

// src: modding community (NiUpdateData member names and layout)
class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), camera(nullptr), flags(0), renderObjects(), fadeNodeDepth(0) {}

    float time;
    NiCamera* camera;
    uint32_t flags;
    struct RenderObjectCount {
        uint32_t value;
    };

    RenderObjectCount renderObjects;
    uint32_t fadeNodeDepth;
};

extern NiNode* Main_spWorldRoot;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

struct NavMeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbors[3];
    uint32_t flags;
    unsigned char triangleState[8];
};

class NavMesh {
public:
    virtual ~NavMesh();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
    uint16_t GetTriangleCount() const { return static_cast<uint16_t>(triangles.GetSize()); }
    const NavMeshTriangle& GetTriangle(uint16_t index) const { return triangles[index]; }
    const NiPoint3& GetVertex(uint16_t index) const { return vertices[index]; }

private:
    unsigned char formState[0x28];
    volatile long refCount;
    BSTArray<NiPoint3> vertices;
    BSTArray<NavMeshTriangle> triangles;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* object = 0) : object(object) { if (object) object->IncRefCount(); }
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object) { if (object) object->IncRefCount(); }
    ~BSTSmartPointer() { if (object) object->DecRefCount(); }

    T* get() const { return object; }

private:
    T* object;
};

class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh>> {
public:
    BSTSmartPointer<NavMesh> GetNavMeshByIndex(unsigned int index)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(&NavMeshArray_ArrayAccessLock);
        if (index >= GetSize()) {
            return BSTSmartPointer<NavMesh>();
        }
        return BSTSmartPointer<NavMesh>((*this)[index].get());
    }
};

class TESObjectCELL {
public:
    struct RENDER_TEST_RESULT;
    struct RENDER_TEST_DATA {
        uint32_t maxDrawCalls;
        uint32_t maxTriangles;
        uint32_t maxObjects;
        uint32_t maxLights;
        uint64_t maxRenderTime;
        uint32_t maxPasses;
        void (*report)(const RENDER_TEST_RESULT*, void*);
        void* reportContext;

        RENDER_TEST_DATA();
    };

    static void RenderTestCell(TESObjectCELL* cell, RENDER_TEST_DATA* limits, NiPoint3* position);
    static bool RenderTestPos(TESObjectCELL* cell, const NiPoint3& position, RENDER_TEST_DATA* limits);

private:
    struct LoadedCellData {
        unsigned char loadedState[0x1c0];
        NiNode* cell3D;
    };

    NiNode* Get3D() const { return loadedData ? loadedData->cell3D : 0; }

    unsigned char cellState[0x68];
    NavMeshArray* navMeshes;
    unsigned char referenceState[0x60];
    LoadedCellData* loadedData;
};

extern "C" void TESObjectCELL_DefaultRenderTestCallback(const TESObjectCELL::RENDER_TEST_RESULT*, void*);

inline TESObjectCELL::RENDER_TEST_DATA::RENDER_TEST_DATA()
    : maxDrawCalls(1200), maxTriangles(800000), maxObjects(100), maxLights(15), maxRenderTime(UINT64_MAX),
      maxPasses(8), report(TESObjectCELL_DefaultRenderTestCallback), reportContext(0)
{}

struct RenderTestReferenceVisitor {
    TESObjectCELL* cell;
    TESObjectCELL::RENDER_TEST_DATA* limits;
    RenderTestReferenceVisitor(TESObjectCELL* cell, TESObjectCELL::RENDER_TEST_DATA* limits)
        : cell(cell), limits(limits), passed(true) {}
    bool passed;
};

extern "C" int TESObjectCELL_ForEachReference_TestRefs(TESObjectCELL*, RenderTestReferenceVisitor&);

// src: PC_PDB_2019 0x1403bea10
void TESObjectCELL::RenderTestCell(TESObjectCELL* cell, RENDER_TEST_DATA* limits, NiPoint3* position)
{
    if (!cell) {
        return;
    }
    if (!cell->Get3D()) {
        return;
    }

    const NiNode& cameraRoot = *Main_spWorldRoot;
    RENDER_TEST_DATA defaultLimits;
    if (limits == nullptr) {
        limits = &defaultLimits;
    }

    const NiPoint3 savedPosition = cameraRoot.GetCamera()->GetLocalTranslate();
    const NiMatrix3 savedRotation = cameraRoot.GetCamera()->GetLocalRotate();

    if (!position) {
        NavMeshArray* meshes = cell->navMeshes;
        if (meshes && meshes->GetSize()) {
            // The first pass takes and releases a reference to each mesh.
            for (unsigned int index = 0; index < meshes->GetSize(); ++index) {
                meshes->GetNavMeshByIndex(index);
            }

            for (unsigned int index = 0; index < meshes->GetSize(); ++index) {
                const BSTSmartPointer<NavMesh> meshRef = meshes->GetNavMeshByIndex(index);
                const NavMesh* mesh = meshRef.get();
                if (!mesh) {
                    continue;
                }

                const uint16_t triangleCount = mesh->GetTriangleCount();
                for (uint16_t triangleIndex = 0; triangleIndex < triangleCount; ++triangleIndex) {
                    const NavMeshTriangle& triangle = mesh->GetTriangle(triangleIndex);
                    NiPoint3 center(mesh->GetVertex(triangle.vertices[0]));
                    center += mesh->GetVertex(triangle.vertices[1]);
                    center += mesh->GetVertex(triangle.vertices[2]);
                    const NiPoint3 testPosition(center.x * 0.333333f, center.y * 0.333333f,
                                               center.z * 0.333333f + 118.0f);
                    RenderTestPos(cell, testPosition, limits);
                }
            }
        } else {
            RenderTestReferenceVisitor visitor(cell, limits);
            TESObjectCELL_ForEachReference_TestRefs(cell, visitor);
        }
    } else {
        RenderTestPos(cell, *position, limits);
    }

    cameraRoot.GetCamera()->SetLocalTranslate(savedPosition);
    cameraRoot.GetCamera()->SetLocalRotate(savedRotation);
    NiUpdateData update;
    NiCamera* camera = cameraRoot.GetCamera();
    camera->Update(update);
}
}   // namespace ns_TESObjectCELL_RenderTestCell

// @f4 0x1403bf7f0
namespace ns_TESObjectCELL_LoadRenderFailureData {
extern const char string_178[];
class BSFile {
public:
  struct Methods {
    void *beforeRead[5];
    unsigned __int64 (*read)(BSFile *, void *, unsigned __int64);
    void *beforeSeek[3];
    bool (*seek)(BSFile *, int, int);
    void *tell;
    unsigned __int64 (*size)(BSFile *);
  } *methods;
  unsigned __int64 position;
};
class NiMatrix3 {
public:
  __declspec(align(16)) float entry[3][4];
};
class TESObjectCELL : public TESForm {
public:
  struct RENDER_FAILURE_DATA {
    unsigned draws, triangles, lights, shadows;
    unsigned __int64 resourceSize;
    unsigned type;
    TESObjectCELL *cell;
    float x, y, z;
    NiMatrix3 rotationStorage;
    RENDER_FAILURE_DATA()
        : draws(1200), triangles(800000), lights(100), shadows(15),
          resourceSize(~0ULL), type(8) {}
  };
  static void LoadRenderFailureData(BSFile *,
                                    BSSimpleList<RENDER_FAILURE_DATA *> *);
};
extern __declspec(thread) unsigned etMemContextS_2;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, unsigned __int64, unsigned, bool);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void NiMatrix3_FromEulerAnglesXYZ(NiMatrix3 *, float, float, float);
extern const float DEG_TO_RAD_TESObjectCELL;
extern void *operator_new_array(unsigned __int64);
extern void operator_delete_array(void *);
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 103; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
inline void *AllocateRecord(size_t size) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

// src: PC_PDB_2019 0x1403bf7f0
void TESObjectCELL::LoadRenderFailureData(
    BSFile *apFile, BSSimpleList<RENDER_FAILURE_DATA *> *apOutList) {
  MemoryContext context;
  if (!apFile || !apOutList || !apFile->methods->seek(apFile, 0, 0))
    return;
  unsigned size = static_cast<unsigned>(apFile->methods->size(apFile));
  char *buffer = static_cast<char *>(operator_new_array(size));
  apFile->position += apFile->methods->read(apFile, buffer, size);
  unsigned lineNumber = 0;
  unsigned used = 0;
  char *line = buffer;
  char *end = strchr(line, '\n');
  while (end) {
    *end = 0;
    unsigned length = static_cast<unsigned>(strlen(line));
    if (lineNumber) {
      RENDER_FAILURE_DATA *record =
          new (AllocateRecord(sizeof(RENDER_FAILURE_DATA))) RENDER_FAILURE_DATA;
      unsigned icellID = 0;
      float fz = 0, fy = 0, fx = 0;
      sscanf_s(line, string_178, &icellID, &record->x, &record->y,
               &record->z, &fx, &fy, &fz, &record->resourceSize, &record->draws,
               &record->triangles, &record->lights, &record->shadows);
      TESObjectCELL *cell =
          dynamic_cast<TESObjectCELL *>(TESForm_GetFormByNumericID(icellID));
      const float scale = DEG_TO_RAD_TESObjectCELL;
      record->cell = cell;
      fx *= scale;
      fy *= scale;
      fz *= scale;
      NiMatrix3_FromEulerAnglesXYZ(&record->rotationStorage, fx, fy, fz);
      typedef BSSimpleList<RENDER_FAILURE_DATA *> Node;
      Node *tail = apOutList;
      while (tail->m_pkNext)
        tail = tail->m_pkNext;
      if (tail->m_item) {
        const Node entry = {record, 0};
        tail->m_pkNext = new (AllocateRecord(sizeof(Node))) Node(entry);
      } else
        tail->m_item = record;
    }
    used += length;
    ++lineNumber;
    if (used >= size)
      break;
    line = end + 1;
    end = strchr(line, '\n');
  }
  operator_delete_array(buffer);
}
}   // namespace ns_TESObjectCELL_LoadRenderFailureData

// @f4 0x1403bfbc0
namespace ns_TESObjectCELL_LightMarkerNode {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class Ref
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long refCount;
};

class Handle
{
public:
    Ref* ptr;
    Handle() throw() : ptr(0) {}
    Handle(Ref* p) throw()
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        ptr = p;
    }
    ~Handle() throw()
    {
        Ref* p = ptr;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    operator Ref*() const { return ptr; }
};

struct Inner
{
    char pad[0x1c8];
    Ref* ref;
};

struct Owner
{
    char pad[0xd0];
    Inner* inner;
};

Ref* TESObjectCELL_LightMarkerNode(Owner* self)
{
    Inner* inner = self->inner;
    return inner ? Handle(inner->ref) : Handle();
}
}   // namespace ns_TESObjectCELL_LightMarkerNode

// @f4 0x1403bfc70
namespace ns_TESObjectCELL_SoundMarkerNode {
// src: RTTI. Only the reference-counting interface is needed here.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long IncRefCount()
    {
        return _InterlockedIncrement(&m_uiRefCount);
    }

    long DecRefCount()
    {
        const long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

private:
    long m_uiRefCount; // src: modding community
};

// src: PC_PDB_2019. The intermediate bases are omitted from this view.
class NiNode : public NiRefObject {};

// src: PC_PDB_2019. Intrusive pointer to a reference-counted scene object.
template <class T>
class NiPointer {
public:
    NiPointer(T* object = nullptr) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& other)
    {
        T* object = other;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }

    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

private:
    T* m_pObject; // src: modding community
};

struct LOADED_CELL_DATA {
    // The preceding loaded state is outside this view.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    NiPointer<NiNode> spSoundMarkerNode; // src: reasoned from SoundMarkerNode
};

// src: PC_PDB_2019 0x1403bfc70
class TESObjectCELL {
public:
    NiNode* SoundMarkerNode() const;

private:
    // The TESForm and TESFullName base subobjects precede the cell members.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    // Cell resources, references, and water state precede the cell lock.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    BSSpinLock kSpinLock;
    union {
        class TESWorldSpace* pWorldSpace;
        unsigned int iTempDataOffset;
    };
    LOADED_CELL_DATA* pLoadedData;
};

// src: PC_PDB_2019 0x1403bfc70
NiNode* TESObjectCELL::SoundMarkerNode() const
{
    return pLoadedData ? pLoadedData->spSoundMarkerNode : nullptr;
}
}   // namespace ns_TESObjectCELL_SoundMarkerNode

// @f4 0x1403bfd20
namespace ns_TESObjectCELL_CombinedObjectNode {
// addr: 0x1403bfd20
// src: reasoned; PC_PDB_2019 0x1403bfd20 (TESObjectCELL::CombinedObjectNode)

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned int DecRefCount() throw() {
        unsigned int c = _InterlockedDecrement(&m_uiRefCount);
        if (c == 0) DeleteThis();
        return c;
    }
    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) throw() : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& kPointer) throw() {
        T* pObject = kPointer.m_pObject;
        if (pObject) {
            pObject->IncRefCount();
        }
        m_pObject = pObject;
    }
    ~NiPointer() throw() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiNode : public NiRefObject {};

struct LOADED_CELL_DATA {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    NiPointer<NiNode> spTESObjectCELL_CombinedObjectNode;
};

class TESObjectCELL_1403bfd20 {
public:
    NiNode* TESObjectCELL_CombinedObjectNode() const;

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

NiNode* TESObjectCELL_1403bfd20::TESObjectCELL_CombinedObjectNode() const {
    return pLoadedData ? pLoadedData->spTESObjectCELL_CombinedObjectNode : nullptr;
}
}   // namespace ns_TESObjectCELL_CombinedObjectNode

// @f4 0x1403bfdd0
namespace ns_TESObjectCELL_CullNonMarkerNodeMarkers {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void CullChildMarkers(bool cull);
};

template <class T> class NiPointer {
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) { if (ptr) ptr->IncRefCount(); }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](ptrdiff_t index) const { return static_cast<const T*>(data)[index]; }
};

class TESObjectCELL : public TESForm {
public:
    void CullNonMarkerNodeMarkers(bool cull);

private:
    char beforeReferences[0x70 - sizeof(TESForm)];
    BSTArray<NiPointer<TESObjectREFR> > references;
};

// src: PC_PDB_2019 0x1403bfdd0
void TESObjectCELL::CullNonMarkerNodeMarkers(bool cull)
{
    for (ptrdiff_t index = static_cast<int32_t>(references.size - 1); index >= 0; --index) {
        NiPointer<TESObjectREFR> ref(references[index]);
        if (ref.get())
            ref->CullChildMarkers(cull);
    }
}
}   // namespace ns_TESObjectCELL_CullNonMarkerNodeMarkers

// @f4 0x1403c0770
namespace ns_TESObjectCELL_InitHavok {
class CellHfCollision;
class ExtraDataList;
class NiAVObject;
class TESObjectCELL;
class bhkWorld;
struct bhkIAddToWorld;
extern class bhkWorld *ExtraDataList_GetbhkWorld(ExtraDataList const *self);
extern void TESObjectCELL_CalcRefCenterPoint(TESObjectCELL *self, NiPoint3 &aOutCenter);
extern class bhkWorld *TESObjectCELL_CreateWorld(NiPoint3 &arCenter, TESObjectCELL *apCell);
extern void ExtraDataList_SetbhkWorld(ExtraDataList *self, class bhkWorld *apWorld);
extern class CellHfCollision *ExtraDataList_GetCellHfCollision(ExtraDataList const *self);
extern void ExtraDataList_SetCellHfCollision(ExtraDataList *self, class CellHfCollision *apHeightField);
extern bool bhkWorld_AddObjects(bhkWorld *self, class NiAVObject *apObject, bool abRecurse, bool abNotify,
                          unsigned int aiGroup, bool abForce, struct bhkIAddToWorld const *apAddToWorld);

extern __declspec(thread) unsigned etMemContextS_2;
struct ScopedMemoryContext {
  unsigned uiPrevious;
  explicit ScopedMemoryContext(unsigned auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
  ~ScopedMemoryContext() { etMemContextS_2 = uiPrevious; }
};

class CellHfCollision {
public:
  CellHfCollision();
  static void *operator new(size_t aSize) throw() { return MemoryManager::Instance().Allocate(aSize, 0, false); }
  char state[0x28];
};

class bhkWorld {
public:
  bool AddObjects(NiAVObject *apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce,
                  const bhkIAddToWorld *apAddToWorld);
};
struct WorldManager {
  bhkWorld *world;
};
extern WorldManager *BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr) {
      unsigned count = _InterlockedDecrement(&ptr->refCount);
      if (!count)
        ptr->DeleteThis();
    }
  }
  operator T *() const { return ptr; }
};
class BSTIteratorBase {
public:
  ~BSTIteratorBase() {}
};
template <class T> struct ArrayIterator : BSTIteratorBase {
  T *current;
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  bool operator!=(const ArrayIterator &rhs) const { return current != rhs.current; }
  void operator++() { ++current; }
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  ArrayIterator<T> begin() {
    T *first = nullptr;
    if (size)
      first = static_cast<T *>(data);
    return first;
  }
  ArrayIterator<T> end() { return !size ? nullptr : static_cast<T *>(data) + size; }
};
struct LOADED_CELL_DATA {
  char cellState[0xc0];
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> PreCombinedA;
};
class TESObjectCELL {
  char formAndLockState[0x40];
  unsigned short sCellFlags;
  char state[6];
  ExtraDataList *spExtraList;
  char referencesAndWorld[0x80];
  LOADED_CELL_DATA *pLoadedData;
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
  bhkWorld *GetbhkWorld() const { return IsInterior() ? ExtraDataList_GetbhkWorld(spExtraList) : BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->world; }

public:
  void InitHavok();
};

// src: PC_PDB_2019 0x1403c0770
void TESObjectCELL::InitHavok() {
  bhkWorld *world = GetbhkWorld();
  if (IsInterior() && !world) {
    NiPoint3 org;
    TESObjectCELL_CalcRefCenterPoint(this, org);
    world = TESObjectCELL_CreateWorld(org, this);
    ExtraDataList_SetbhkWorld(spExtraList, world);
  }
  if (!ExtraDataList_GetCellHfCollision(spExtraList)) {
    ScopedMemoryContext kContext(0x32);
    ExtraDataList_SetCellHfCollision(spExtraList, new CellHfCollision);
  }
  if (pLoadedData && pLoadedData->PreCombinedA.size && world) {
    for (auto object : pLoadedData->PreCombinedA)
      world->AddObjects(object, true, false, 0, false, 0);
  }
}
}   // namespace ns_TESObjectCELL_InitHavok

// @f4 0x1403c0d10
namespace ns_TESObjectCELL_Revert {
extern __declspec(thread) uint32_t etMemContextS_2;

extern "C" void TESForm_Revert(void*, void*) throw();
extern "C" void ExtraDataList_SetSeenData(void*, uint32_t) throw();
extern "C" void ExtraDataList_SetDetachTime(void*, uint32_t) throw();

struct TLSGuard {
    uint32_t old;
    TLSGuard(uint32_t v) throw() { old = etMemContextS_2; etMemContextS_2 = v; }
    ~TLSGuard() throw() { etMemContextS_2 = old; }
};

struct Arg {
    uint8_t pad[0x44];
    uint32_t flags;

    bool GetBit30() const { return ((flags >> 30) & 1) != 0; }
};

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(uint32_t) throw();

    uint8_t pad[0x3a];
    uint16_t flags;
    uint32_t pad2;
    void* sub;

    void TESObjectCELL_Revert(Arg* arg);
};

void Obj::TESObjectCELL_Revert(Arg* arg)
{
    TLSGuard guard(0x67);
    TESForm_Revert(this, arg);
    this->flags = 0;
    if (arg->flags & 0x80000000)
    {
        ExtraDataList_SetSeenData(this->sub, 0);
        this->flags &= 0xfffe;
        this->v14(0x80000000);
    }
    if (arg->GetBit30())
    {
        ExtraDataList_SetDetachTime(this->sub, 0);
        this->v14(0x70000000);
    }
}
}   // namespace ns_TESObjectCELL_Revert

// @f4 0x1403c19d0
namespace ns_TESObjectCELL_GetIntSeenSection {
extern __declspec(thread) uint32_t etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previous; }

private:
    uint32_t previous;
};

void* AllocateDefaultAlignedBytes(size_t size);

class SeenData {
public:
    virtual ~SeenData();

protected:
    uint32_t seenBits[8];
};

class IntSeenData : public SeenData {
public:
    IntSeenData(char x, char y);
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }

    char sectionX;
    char sectionY;
    IntSeenData* nextSection;
};

class ExtraDataList {
public:
    SeenData* GetSeenData() const;
    void SetSeenData(SeenData* data);
};

class BaseFormComponent;
class TESFile;

enum CellChangeFlags { kSeenDataChanged = static_cast<int>(0x80000000u) };

class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual bool LoadPartial(TESFile* file);
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool copyEditorId, void* formMap);
    virtual bool AddChange(int flags);
};

class TESObjectCELL : public TESForm {
public:
    IntSeenData* GetIntSeenSection(char x, char y, bool create);

private:
    enum { kInterior = 1 };
    unsigned char cellState[0x38];
    uint8_t cellFlags;
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x1403c19d0
IntSeenData* TESObjectCELL::GetIntSeenSection(char x, char y, bool create)
{
    AutoMemContext memoryContext(0x67);
    IntSeenData* section = nullptr;
    if (cellFlags & kInterior) {
        section = dynamic_cast<IntSeenData*>(extraList->GetSeenData());
        IntSeenData* previous = nullptr;
        while (section && (section->sectionX != x || section->sectionY != y)) {
            previous = section;
            section = section->nextSection;
        }
        if (!section && create) {
            if (previous) {
                section = new IntSeenData(x, y);
                previous->nextSection = section;
            } else {
                section = new IntSeenData(x, y);
                extraList->SetSeenData(section);
                AddChange(kSeenDataChanged);
            }
        }
    }
    return section;
}
}   // namespace ns_TESObjectCELL_GetIntSeenSection

// @f4 0x1403c23e0
namespace ns_TESObjectCELL_AttachObjectToMultibounds_TESObjectCELL {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// A cell of the world.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    // src: f4decomp_symbols.json (TESObjectCELL::AttachObjectToMultibounds)
    void AttachObjectToMultibounds(TESObjectREFR* apRef, bool aForceRoomTest, bool aMultipleRoomTest);
    void AttachObjectToMultibounds(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool aForceRoomTest, bool aMultipleRoomTest);
};

// Attaches the handle's reference to the cell's multibounds.
// src: PC_PDB_2019 0x1403c23e0
void TESObjectCELL::AttachObjectToMultibounds(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool aForceRoomTest, bool aMultipleRoomTest)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahRef);
    AttachObjectToMultibounds(spref, aForceRoomTest, aMultipleRoomTest);
}
}   // namespace ns_TESObjectCELL_AttachObjectToMultibounds_TESObjectCELL

// @f4 0x1403c2470
namespace ns_TESObjectCELL_AttachObjectToMultibounds_TESObjectREFR_bool_bool {
class NiNode;
class NiAVObject {
public:
  char objectState[0x28];
  NiNode *m_parent;
};
class TESObjectREFR;
class BSOcclusionShape;
class BSPortalGraph {
public:
  void AddOccluder(BSOcclusionShape *);
};
class ExtraDataList {
public:
  TESObjectREFR *GetMultiBoundRef() const;
  BSOcclusionShape *GetOcclusionShape();
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0xc0];
  TESForm *pObjectReference;
  char loadedState[0x18];
  ExtraDataList *spExtraList;
  NiAVObject *GetCurrent3D() {
    struct Methods {
      void *referenceMethods[178];
      NiAVObject *(*getCurrent3D)(TESObjectREFR *);
    };
    return (*reinterpret_cast<Methods **>(this))->getCurrent3D(this);
  }
  bool HasFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
extern TESForm *pPortalMarker, *pRoomMarker_2;
extern bool bUseMultibounds_uValue_str;
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned saved;
  MemoryContext() : saved(etMemContextS_2) { etMemContextS_2 = 103; }
  ~MemoryContext() { etMemContextS_2 = saved; }
};
struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
struct RoomNode {
  char keys[32];
  RoomNode *next;
  char handles[64];
  unsigned occupied;
  char children[20];
};
struct RoomSet {
  BSTObjectArenaScrapAlloc allocator;
  unsigned count, capacity;
  RoomNode *root;
  RoomNode *freeNode;
  ~RoomSet();
  RoomSet() : count(0), capacity(8), root(0), freeNode(0) {
    RoomNode *node =
        static_cast<RoomNode *>(allocator.Allocate(sizeof(RoomNode)));
    node->occupied = 0;
    node->next = 0;
    root = node;
  }
};
extern void BSTBTreePolicy_dtor_ExtraDataList(RoomSet *);
inline RoomSet::~RoomSet() { BSTBTreePolicy_dtor_ExtraDataList(this); }
struct MultiboundMap {
  void *traits;
  char table[40];
};
struct LoadedCellData {
  char nodes[0x60];
  MultiboundMap multibounds;
};
class TESWorldSpace {
public:
  char worldData[0x168];
  MultiboundMap *pMultiboundRefMap;
};
class TESObjectCELL;
struct RoomVisitor {
  RoomSet &examined;
  bool &forceTest;
  bool &testRooms;
  TESObjectREFR *&ref;
  NiAVObject *&child;
  TESObjectCELL *cell;
  bool &attached;
  bool &foundRoom;
  bool &multipleRoomTest;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_2c43fc5d(void *, RoomVisitor &);
extern bool TESObjectCELL_AttemptNearbyRoomAttach(TESObjectCELL *, TESObjectREFR *, NiAVObject *,
                          RoomSet &, bool &);
extern bool AttemptPortalListAttach_TESObjectCELL_TESObjectREFR_NiAVObject(TESObjectCELL *, TESObjectREFR *, NiAVObject *);
extern void AttachToStaticOrActorNode(TESObjectCELL *, TESObjectREFR *, NiAVObject *);
class TESObjectCELL : public TESForm {
public:
  char cellComponents[0x20];
  unsigned short sCellFlags;
  char references[0x86];
  TESWorldSpace *pWorldSpace;
  LoadedCellData *pLoadedData;
  NiNode *DynamicNode() const;
  BSPortalGraph *GetPortalGraph() const;
  bool AttemptMultiboundRefMapAttach(TESObjectREFR *apRef, NiAVObject *apRef3D,
                                     bool aFindMultibound, bool aForceRoomTest,
                                     bool aMultipleRoomTest,
                                     RoomSet &arMultiboundsExamined,
                                     bool &arFoundRoom) {
    bool attached = false;
    RoomVisitor visitor = {arMultiboundsExamined,
                           aForceRoomTest,
                           aFindMultibound,
                           apRef,
                           apRef3D,
                           this,
                           attached,
                           arFoundRoom,
                           aMultipleRoomTest};
    MultiboundMap *map = (sCellFlags & 1) ? &pLoadedData->multibounds
                                          : pWorldSpace->pMultiboundRefMap;
    BSTScatterTableBase_ForEachImpl_lambda_2c43fc5d(map->table, visitor);
    return attached;
  }
  void AttachObjectToMultibounds(TESObjectREFR *, bool, bool);
};
// src: PC_PDB_2019 0x1403c2470
void TESObjectCELL::AttachObjectToMultibounds(TESObjectREFR *apRef,
                                              bool aForceRoomTest,
                                              bool aMultipleRoomTest) {
  MemoryContext context;
  if (!apRef)
    return;
  NiAVObject *child = apRef->GetCurrent3D();
  if (!child || !pLoadedData || apRef->HasFlag(14))
    return;
  TESForm *object = apRef->pObjectReference;
  if (object == pPortalMarker || object == pRoomMarker_2 ||
      child->m_parent == DynamicNode())
    return;
  bool testRooms = false;
  if (bUseMultibounds_uValue_str && !apRef->spExtraList->GetMultiBoundRef()) {
    unsigned type = object->cFormType;
    switch (type) {
    case 45:
    case 46:
    case 51:
    case 52:
    case 90:
      break;
    default:
      testRooms = true;
      break;
    }
  }
  if (testRooms || aForceRoomTest) {
    bool foundRoom = false;
    RoomSet multiboundsExamined;
    if (aMultipleRoomTest ||
        !TESObjectCELL_AttemptNearbyRoomAttach(this, apRef, child, multiboundsExamined, foundRoom)) {
      bool attached = AttemptMultiboundRefMapAttach(
          apRef, child, testRooms, aForceRoomTest, aMultipleRoomTest,
          multiboundsExamined, foundRoom);
      if (!attached && !foundRoom && !AttemptPortalListAttach_TESObjectCELL_TESObjectREFR_NiAVObject(this, apRef, child) &&
          !foundRoom)
        AttachToStaticOrActorNode(this, apRef, child);
    }
  }
  if (apRef->spExtraList->GetOcclusionShape() && object->cFormType != 34)
    GetPortalGraph()->AddOccluder(apRef->spExtraList->GetOcclusionShape());
}
}   // namespace ns_TESObjectCELL_AttachObjectToMultibounds_TESObjectREFR_bool_bool

// @f4 0x1403c2a00
namespace ns_TESObjectCELL_CreatePortalGraph {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

extern char MemoryManager_Instance_cbuffer;        // MemoryManager cbuffer (the singleton's storage)
extern uint32_t MemoryManager_Instance_uiinitFence;    // MemoryManager uiInitFence (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
    }
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence) throw();
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPortalGraph : public NiRefObject
{
public:
    BSPortalGraph() throw();

    char pad10[0xc0 - 0x10];
    uint32_t uiWorldID;   // +0xc0
};

class TESWorldSpace
{
public:
    BSPortalGraph* CreatePortalGraph() throw();
};

struct LOADED_CELL_DATA
{
    char pad000[0x1b8];
    NiPointer<BSPortalGraph> spPortalGraph;   // +0x1b8
};

class TESObjectCELL
{
public:
    BSPortalGraph* CreatePortalGraph();

    char pad00[0x14];
    uint32_t formID;             // +0x14 (TESForm)
    char pad18[0x40 - 0x18];
    uint16_t sCellFlags;         // +0x40
    char pad42[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;  // +0xc8
    LOADED_CELL_DATA* pLoadedData;   // +0xd0
};

// src: PC_PDB_2019 0x1403c2a00
BSPortalGraph* TESObjectCELL::CreatePortalGraph()
{
    ScopedMemoryContext scope(0x18);
    if (!pLoadedData->spPortalGraph) {
        if (sCellFlags & 1) {
            void* memory = MemoryManager::GetSingleton().Allocate(sizeof(BSPortalGraph), 0, false);
            pLoadedData->spPortalGraph = memory ? new (memory) BSPortalGraph : 0;
            pLoadedData->spPortalGraph->uiWorldID = formID;
        } else {
            pWorldSpace->CreatePortalGraph();
            pLoadedData->spPortalGraph = 0;
        }
    }
    return pLoadedData->spPortalGraph;
}
}   // namespace ns_TESObjectCELL_CreatePortalGraph

// @f4 0x1403c2b40
namespace ns_TESObjectCELL_ClearPortalGraph {
class BSPortalGraph;
class ShadowSceneNode;
class TESObjectCELL;
class TESWorldSpace;
class ShadowSceneNode {
public:
    void SetPortalGraph(BSPortalGraph *);
};
class TESObjectCELL {
public:
    void ClearPortalGraph();
};
class TESWorldSpace {
public:
    void ClearPortalGraph();
};

extern uint8_t * BSShaderManager_St;
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_13(int64_t * v1, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v4 + 8))(v4);
    }
    return count;
}

// src: PC_PDB_2019 0x1403c2b40
void TESObjectCELL::ClearPortalGraph()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    int64_t v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x18);
    if ((*(int64_t *)(self + 0xd0) != 0) && (v3 = *(int64_t *)(*(int64_t *)(self + 0xd0) + 0x1b8), v3 != 0)) {
        if ((((uint8_t)self[0x40] & 1) != 0) && (*(int64_t *)(BSShaderManager_St + 0x238) == v3)) {
            ((ShadowSceneNode *)(BSShaderManager_St))->SetPortalGraph((BSPortalGraph *)((uint8_t *)0x0));
        }
        v4 = *(int64_t **)(*(int64_t *)(self + 0xd0) + 0x1b8);
        if (v4 != (int64_t *)0x0) {
            *(uint64_t *)(*(int64_t *)(self + 0xd0) + 0x1b8) = 0;
            v1 = v4 + 1;
            decref_13(v1, v4);
        }
        if ((((uint8_t)self[0x40] & 1) == 0) && (*(uint8_t **)(self + 200) != (uint8_t *)0x0)) {
            ((TESWorldSpace *)(*(uint8_t **)(self + 200)))->ClearPortalGraph();
        }
    }
    return;
}
}   // namespace ns_TESObjectCELL_ClearPortalGraph

// @f4 0x1403c33d0
namespace ns_TESObjectCELL_GetWaterHeightForLoadedData {

class TESObjectREFR;
class hkShapeWrapper;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMonitorStream_m_instance;
extern const float fBS2HkScaleSC_TESObjectCELL;
extern __m128 vBS2HkScaleSC_TESObjectCELL;
extern __m128 xmm_3f8000003f8000003f8000003f800000;
extern __m128 g_vectorfConstants_34_m128_f32_0;
extern __m128 DirectX_g_XMMask3;
extern __m128i DirectX_g_XMIdentityR3;
extern const char string_92[];

class NiNode;
class NiAVObject;
class hknpShape;
class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class bhkNPCollisionObject;
struct hknpCollisionResult;

void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);

class NiAVObject {
public:
    virtual void VSlot000(); virtual void VSlot001(); virtual void VSlot002(); virtual void VSlot003();
    virtual NiNode* AsNode(); virtual void VSlot005(); virtual void VSlot006(); virtual hkShapeWrapper* GetShape();
};

class TESObjectREFRFormPart {
public:
    virtual void VSlot000(); virtual void VSlot001(); virtual void VSlot002(); virtual void VSlot003();
    virtual void VSlot004(); virtual void VSlot005(); virtual void VSlot006(); virtual void VSlot007();
    virtual void VSlot008(); virtual void VSlot009(); virtual void VSlot010(); virtual void VSlot011();
    virtual void VSlot012(); virtual void VSlot013(); virtual void VSlot014(); virtual void VSlot015();
    virtual void VSlot016(); virtual void VSlot017(); virtual void VSlot018(); virtual void VSlot019();
    virtual void VSlot020(); virtual void VSlot021(); virtual void VSlot022(); virtual void VSlot023();
    virtual void VSlot024(); virtual void VSlot025(); virtual void VSlot026(); virtual void VSlot027();
    virtual void VSlot028(); virtual void VSlot029(); virtual void VSlot030(); virtual void VSlot031();
    virtual void VSlot032(); virtual void VSlot033(); virtual void VSlot034(); virtual void VSlot035();
    virtual void VSlot036(); virtual void VSlot037(); virtual void VSlot038(); virtual void VSlot039();
    virtual void VSlot040(); virtual void VSlot041(); virtual void VSlot042(); virtual void VSlot043();
    virtual void VSlot044(); virtual void VSlot045(); virtual void VSlot046(); virtual void VSlot047();
    virtual void VSlot048(); virtual bool IsLoaded3D() const; virtual void VSlot050(); virtual void VSlot051();
    virtual void VSlot052(); virtual void VSlot053(); virtual void VSlot054(); virtual void VSlot055();
    virtual void VSlot056(); virtual void VSlot057(); virtual void VSlot058(); virtual void VSlot059();
    virtual void VSlot060(); virtual void VSlot061(); virtual void VSlot062(); virtual void VSlot063();
    virtual void VSlot064(); virtual void VSlot065(); virtual void VSlot066(); virtual void VSlot067();
    virtual void VSlot068(); virtual void VSlot069(); virtual void VSlot070(); virtual void VSlot071();
    virtual void VSlot072(); virtual void VSlot073(); virtual void VSlot074(); virtual void VSlot075();
    virtual void VSlot076(); virtual void VSlot077(); virtual void VSlot078(); virtual void VSlot079();
    virtual void VSlot080(); virtual void VSlot081(); virtual void VSlot082(); virtual void VSlot083();
    virtual void VSlot084(); virtual void VSlot085(); virtual void VSlot086(); virtual void VSlot087();
    virtual void VSlot088(); virtual void VSlot089(); virtual void VSlot090(); virtual void VSlot091();
    virtual void VSlot092(); virtual void VSlot093(); virtual void VSlot094(); virtual void VSlot095();
    virtual void VSlot096(); virtual void VSlot097(); virtual void VSlot098(); virtual void VSlot099();
    virtual void VSlot100(); virtual void VSlot101(); virtual void VSlot102(); virtual void VSlot103();
    virtual void VSlot104(); virtual void VSlot105(); virtual void VSlot106(); virtual void VSlot107();
    virtual void VSlot108(); virtual void VSlot109(); virtual void VSlot110(); virtual void VSlot111();
    virtual void VSlot112(); virtual void VSlot113(); virtual void VSlot114(); virtual void VSlot115();
    virtual void VSlot116(); virtual void VSlot117(); virtual void VSlot118(); virtual void VSlot119();
    virtual void VSlot120(); virtual void VSlot121(); virtual void VSlot122(); virtual void VSlot123();
    virtual void VSlot124(); virtual void VSlot125(); virtual void VSlot126(); virtual void VSlot127();
    virtual void VSlot128(); virtual void VSlot129(); virtual void VSlot130(); virtual void VSlot131();
    virtual void VSlot132(); virtual void VSlot133(); virtual void VSlot134(); virtual void VSlot135();
    virtual void VSlot136(); virtual void VSlot137(); virtual void VSlot138(); virtual void VSlot139();
    virtual NiAVObject* Get3D() const;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESObjectREFRFormPart, public BSHandleRefObject {
public:
    uint64_t unk30;
    unsigned char pad_38[0xd8 - 0x38];
    float fWaterHeight;
    RefHandle GetHandle();
};

class NiNode : public NiAVObject {
public:
    unsigned char pad_08[0x120];
    NiAVObject** m_kChildren;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }
    T* m_pObject;
};

class HandleEntry {
public:
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
    unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
    unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Q14: the handle manager's GetSmartPointer (const handle form), defined in this unit as in the game's header
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    if (aHandle.iBits) {
        const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
        const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class hknpTriangleShape {
public:
    virtual ~hknpTriangleShape();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void deleteThisReferencedObject();
    __forceinline void removeReference()
    {
        if (m_memSizeAndFlags) {
            uint32_t uiOld;
            uint32_t uiNew;
            do {
                uiOld = m_memSizeAndRefCount;
                uiNew = (uiOld & 0xFFFF0000) | (((uiOld & 0xFFFF) - 1) & 0xFFFF);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)uiNew, (long)uiOld) != uiOld);
            if ((uiNew & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hknpMaterialId {
    hknpMaterialId() : m_value(0xffff) {}
    uint16_t m_value;
};

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

struct hknpPointQuery : public hknpCollisionQuery {
    __m128 m_position;
    float m_maxDistance;
};

struct hkRotationBlock {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
};

struct hkTransformBlock {
    hkRotationBlock m_rotation;
    __m128i m_translation;
};

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    uint32_t m_key;
    uint32_t m_size;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformBlock* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_shapeConvexRadius;
    uint32_t m_shapeIsScaled;
    uint32_t m_shapeScaleMode;
    __m128 m_shapeScale;
    __m128 m_shapeScaleOffset;
    hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
        m_shapeScaleOffset = _mm_setzero_ps();
    }
};

class hknpCollisionQueryContext {
public:
    hknpCollisionQueryContext();
    __forceinline ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpShape {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void queryPointImpl(hknpCollisionQueryContext* apContext, const hknpPointQuery& arQuery,
                                const hknpQueryFilterData& arFilterData, const hknpShapeQueryInfo& arShapeInfo,
                                class hknpCollisionQueryCollector* apCollector) const;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0; }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void addHit(const hknpCollisionResult& arHit);
    uint32_t m_hints;
    __m128 m_earlyOutThreshold;
};

struct hknpBodyId {
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    uint32_t m_serialAndIndex;
};

struct hknpCollisionResultBodyInfo {
    void clear()
    {
        m_bodyId = hknpBodyId();
        m_shapeMaterialId = hknpMaterialId();
        m_shapeKey = 0xffffffff;
        m_shapeCollisionFilterInfo = 0;
        m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    uint32_t m_shapeKey;
    uint32_t m_shapeCollisionFilterInfo;
    uint64_t m_shapeUserData;
};

struct hknpCollisionResult {
    hknpCollisionResult()
    {
        m_position = _mm_setzero_ps();
        m_hitResult = 0;
        m_normal = _mm_setzero_ps();
        m_fraction = 3.40282002e+38f;
        m_queryBodyInfo.clear();
        m_hitBodyInfo.clear();
    }
    __m128 m_position;
    __m128 m_normal;
    float m_fraction;
    uint32_t m_queryType;
    hknpCollisionResultBodyInfo m_queryBodyInfo;
    hknpCollisionResultBodyInfo m_hitBodyInfo;
    uint64_t m_hitResult;
};

// Q14: the hit result lives in an intermediate base so it is initialised before the any-hit collector's vtable store.
class hknpCollisionQueryCollectorWithHit : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollectorWithHit() : m_hasHit(false) {}
    virtual ~hknpCollisionQueryCollectorWithHit() {}
    hknpCollisionResult m_hit;
    bool m_hasHit;
};

class hknpAnyHitCollector : public hknpCollisionQueryCollectorWithHit {
public:
    hknpAnyHitCollector() { m_hints = 1; }
    virtual ~hknpAnyHitCollector() {}
    virtual void addHit(const hknpCollisionResult& arHit);
};

struct hknpShapeHolder {
    hknpShape* m_pShape;
};

struct hknpWorldData {
    unsigned char pad_00[0x200];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
};

class hknpWorld {
public:
    unsigned char pad_00[0x200];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
};

class bhkWorld {
public:
    unsigned char pad_00[0x60];
    hknpWorld* spWorldNP;
};

struct hknpBodyTransformSource {
    unsigned char pad_00[0x70];
    NiTransform m_kWorld;
};

class hkMonitorStream {
public:
    struct TimerCommand {
        void setTime() { m_time0 = (uint32_t)__rdtsc(); }
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    char* getEnd() { return m_end; }
    void setEnd(char* apEnd) { m_end = apEnd; }
    void timerBegin(const char* apName)
    {
        if (memoryAvailable()) {
            TimerCommand* pCommand = reinterpret_cast<TimerCommand*>(getEnd());
            pCommand->m_commandAndMonitor = apName;
            pCommand->setTime();
            setEnd(reinterpret_cast<char*>(pCommand + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};
struct hknpShapeHolder;

class bhkPhysicsSystem {
public:
    hknpShapeHolder* GetBodyCinfo(uint32_t auiBodyIndex);
};

struct NPCollisionPart {
    unsigned char pad_00[0x10];
    hknpBodyTransformSource* m_body;
    unsigned char pad_18[8];
    NiPointer<bhkPhysicsSystem> spPhysicsSystem;
    uint32_t iBodyIndex;
    unsigned char pad_28[4];
};

struct ChainInner {
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual int GetType();
    unsigned char pad_08[0x20];
    float fDepth;
};

struct ChainHolder {
    unsigned char pad_00[0x18];
    ChainInner* pInner;
};

class hkShapeWrapper {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual bool ContainsPoint(NiPoint3* apPoint);
    unsigned char pad_08[0x138];
    ChainHolder* pHolder;
};

struct ChainA {
    unsigned char pad_00[0x128];
    NiAVObject** pChild;
};

struct CollisionLambda {
    NPCollisionPart** ppPart;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c(NiAVObject* apRoot, CollisionLambda& arLambda);
NPCollisionPart* bhkNPCollisionObject_GetBody(NPCollisionPart* apPart);


__forceinline void queryPoint(hknpCollisionQueryContext* apContext, const hknpPointQuery& arQuery, const hknpShape& arTargetShape,
                              const hkTransformBlock& arTargetShapeTransform, hknpCollisionQueryCollector* apCollector)
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    pStream->timerBegin("TtQueryPoint");
    hknpQueryFilterData targetShapeFilterData;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo.m_shapeToWorld = &arTargetShapeTransform;
    arTargetShape.queryPointImpl(apContext, arQuery, targetShapeFilterData, targetShapeInfo, apCollector);
    pStream->timerBegin(string_92);
}

struct LOADED_CELL_DATA {
    unsigned char pad_000[0x180];
    BSReadWriteLock kWaterLock;
    unsigned char pad_188[0x20];
    BSSimpleList<RefHandle> WaterRefs;
};

struct ScopedReadLock {
    BSReadWriteLock* m_pLock;
    ScopedReadLock(BSReadWriteLock* apLock) : m_pLock(apLock) { BSReadWriteLock_LockForRead(apLock); }
    ~ScopedReadLock() { if (m_pLock) BSReadWriteLock_UnlockRead(m_pLock); }
};

class TESObjectCELL {
private:
    bool GetWaterHeightForLoadedData(LOADED_CELL_DATA* apLoadedData, bhkWorld* apWorld, const NiPoint3& arPos,
                                     float& arHeight, RefHandle* aphOutWaterRef) const;
};

// src: PC_PDB_2019 0x1403c33d0
bool TESObjectCELL::GetWaterHeightForLoadedData(LOADED_CELL_DATA* apLoadedData, bhkWorld* apWorld,
                                                const NiPoint3& arPos, float& arHeight,
                                                RefHandle* aphOutWaterRef) const
{
    bool bFound = false;
    if (apLoadedData) {
        ScopedReadLock kLock(&apLoadedData->kWaterLock);
        BSSimpleList<RefHandle>* pNode = &apLoadedData->WaterRefs;
        if (pNode) {
            do {
                NiPoint3 pt = arPos;
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(pNode->m_item, spref);
                if (spref && spref->Get3D() && spref->IsLoaded3D()) {
                    NPCollisionPart* pcol = 0;
                    CollisionLambda kLambda = { &pcol };
                    BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c(spref->Get3D(), kLambda);
                    NiNode* pRoot = spref->Get3D()->AsNode();
                    hkShapeWrapper* pChainShape = pRoot->m_kChildren[0]->GetShape();
                    if (pcol && bhkNPCollisionObject_GetBody(pcol)) {
                        hknpAnyHitCollector collector;
                        __m128 targetPointHK;
                        targetPointHK.m128_f32[0] = fBS2HkScaleSC_TESObjectCELL * arPos.x;
                        targetPointHK.m128_f32[1] = fBS2HkScaleSC_TESObjectCELL * arPos.y;
                        targetPointHK.m128_f32[2] = fBS2HkScaleSC_TESObjectCELL * arPos.z;
                        targetPointHK.m128_f32[3] = 0.0f;
                        hknpPointQuery pointQuery;
                        pointQuery.m_position = targetPointHK;
                        pointQuery.m_maxDistance = 0.0f;
                        hknpCollisionQueryContext context;
                        if (apWorld && apWorld->spWorldNP) {
                            context.m_dispatcher = apWorld->spWorldNP->m_collisionQueryDispatcher;
                            hknpShapeHolder* pHolder = pcol->spPhysicsSystem->GetBodyCinfo(pcol->iBodyIndex);
                            hknpBodyTransformSource* pBody = pcol->m_body;
                            if (pBody) {
                                hknpShape* pShape = pHolder->m_pShape;
                                const NiTransform& rWorld = pBody->m_kWorld;
                                hkTransformBlock bodyTransform;
                                bodyTransform.m_rotation.m_col0 = _mm_and_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[0].m_pt), DirectX_g_XMMask3);
                                bodyTransform.m_rotation.m_col1 = _mm_and_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[1].m_pt), DirectX_g_XMMask3);
                                bodyTransform.m_rotation.m_col2 = _mm_and_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[2].m_pt), DirectX_g_XMMask3);
                                bodyTransform.m_translation = _mm_or_si128(
                                    _mm_castps_si128(_mm_mul_ps(_mm_load_ps(&rWorld.m_Translate.x), vBS2HkScaleSC_TESObjectCELL)), DirectX_g_XMIdentityR3);
                                queryPoint(&context, pointQuery, *pShape, bodyTransform, &collector);
                            }
                        }
                        if (collector.m_hasHit) {
                            float fWater = spref->fWaterHeight;
                            if (fWater >= arHeight) {
                                arHeight = fWater;
                                if (aphOutWaterRef)
                                    *aphOutWaterRef = spref->GetHandle();
                            }
                            bFound = true;
                        }
                    } else if (pChainShape) {
                        ChainInner* pInner = pChainShape->pHolder->pInner;
                        if (pInner->GetType() == 1)
                            pt.z = pInner->fDepth;
                        if (pInner->GetType() == 2)
                            pt.z = pInner->fDepth;
                        if (pChainShape->ContainsPoint(&pt)) {
                            float fWater = spref->fWaterHeight;
                            if (fWater >= arHeight) {
                                arHeight = fWater;
                                if (aphOutWaterRef)
                                    *aphOutWaterRef = spref->GetHandle();
                            }
                            bFound = true;
                        }
                    }
                }
                pNode = pNode->m_pkNext;
            } while (pNode);
        }
}
    return bFound;
}
}   // namespace ns_TESObjectCELL_GetWaterHeightForLoadedData

// @f4 0x1403c39b0
namespace ns_TESObjectCELL_AttachToWorldRefHelper {
class TESObjectREFR;
class TESObjectCELL;
class NiNode;
class BSFadeNode;
class NiCamera;
class BGSLocation;
class BGSPrimitive;
class BSOcclusionShape;
class BSExtraData;

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class C>
class NiTFlags
{
public:
    void SetBit(bool abVal, T auiMask) { if (abVal) m_uFlags |= auiMask; else m_uFlags &= ~auiMask; }
    bool GetBit(T auiMask) const { return (m_uFlags & auiMask) != 0; }
    T m_uFlags;
};

class NiAVObject;

class NiAVObject
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual NiNode* IsNode();
    virtual void Unk005();
    virtual BSFadeNode* IsFadeNode();
    uint64_t unk08[32];
    NiTFlags<uint64_t, NiAVObject> uiFlags;
};

class BSFadeNode : public NiAVObject
{
public:
    bool CheckFadeRadius(NiCamera* apCamera);
    uint64_t unk110[18];
    float fCurrentFade;
    float fCurrentDecalFade;
    uint64_t unk1A8;
    uint32_t unk1B0;
    float fFadeAlpha;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t iWriterThread;
    volatile int32_t iLock;
};

class BSReadLockGuard
{
public:
    BSReadLockGuard(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSReadLockGuard() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    uint64_t unk00[3];
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : iHandle(r.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& r) : hHandle(r.hHandle) {}
    H hHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
    BSOcclusionShape* GetOcclusionShape();
    void AddEnableStateChild(ObjectRefHandle aChild);
    void AddActivateRefChild(TESObjectREFR* apRef);
    uint64_t unk00;
    BaseExtraList kExtraList;
    BSReadWriteLock kExtraRWLock;
};

struct ChildEntry
{
    uint32_t iFormID;
    uint32_t unk04;
};

class ExtraChildList
{
public:
    uint64_t unk00[3];
    uint32_t uiFlags;
    uint32_t unk1C;
    union
    {
        ChildEntry kLocal;
        ChildEntry* pHeap;
    };
    uint32_t uiCount;
    uint32_t unk2C;
    uint32_t iParentID;
};

class TESForm
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual bool IsNavMeshObstacle() const;
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual bool IsWater() const;
    virtual void Unk050();
    virtual TESObjectREFR* AsReference();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    bool IsInitiallyDisabled() const { return (iFormFlags >> 11) & 1; }
    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t unk1B;
    uint32_t unk1C;
};

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20[34];
    uint8_t cDoorFlags;
};

class DoorTeleportData
{
public:
    TESObjectREFR* pLinkedDoor;
};

class LoadedRefData
{
public:
    uint64_t unk00[4];
    uint16_t uiFlags;
    bool IsFlagSet() const { return (uiFlags & 2) != 0; }
};

class TESObjectREFR : public TESForm
{
public:
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Get3D() const;
    void RegisterWithPrecomputedVisibility() const;
    static bool AddMasterParticleAddonNodes(NiNode* apNode, bool abForce);
    DoorTeleportData* GetTeleport() const;
    bool GetVisibleDistant() const;
    bool TracksLoadEvents() const;
    bool ShouldPlaySound();
    void AttachSound(bool abForce);
    void AddWaterRefToWaterSystem();
    void AddLight();
    ObjectRefHandle GetHandle();
    ExtraDataList* GetExtraList() const { return pExtraList; }
    BSOcclusionShape* GetOcclusionShape() const { return pExtraList->GetOcclusionShape(); }

    uint64_t unk20[19];
    TESObjectCELL* parentCell;
    uint64_t unkC0[2];
    NiPoint3 data;
    uint32_t unkDC;
    TESBoundObject* pObjectReference;
    uint64_t unkE8;
    LoadedRefData* pLoadedData;
    bool HasParticleAddonFlag() const { if (pLoadedData) return pLoadedData->IsFlagSet(); return false; }

    uint64_t unkF8;
    ExtraDataList* pExtraList;
    uint16_t unk108;
    uint8_t cLoadState;
};

class TESObjectCELL : public TESForm
{
public:
    BGSLocation* GetLocation();
    void AttachObjectToMultibounds(TESObjectREFR* apRef, bool abUpdate, bool abForce);
    void AttachToWorldRefHelper(const NiPointer<TESObjectREFR>& arspRef, bool abPreLoading) const;
};

class BGSTerrainManager
{
public:
    void SetClipVolume(BGSPrimitive* apPrimitive, const NiPoint3& arPos);
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

TESWorldSpace* BGSTerrainManager_GetLODWorld();
void TESObjectDOOR_RequestTransitionCell(TESObjectCELL* apCell);

class TESObjectDOOR
{
public:
    static void AttachTransitionCell(TESObjectREFR& arRef);
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_DEFAULT = 0
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abLoading);
    TESObjectCELL* GetSkyCell() const;
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos);
};

class ModelLoader
{
public:
    bool IsFileQueuedForCell(TESObjectCELL* apCell, bool abCheck);
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abForce);
};

extern unsigned int BGSOnActorAttachEvent_uiIndex;

class BGSOnActorAttachEvent
{
public:
    BGSOnActorAttachEvent(BGSLocation* apLocation, TESObjectREFR* apActor);
    static unsigned int EVENT_INDEX() { return BGSOnActorAttachEvent_uiIndex; }
    BGSLocation* pLocation;
    TESObjectREFR* pActor;
};

class BGSStoryEventManager
{
public:
    template <class T>
    unsigned int AddEvent(const T& arEvent) { return AddEvent(T::EVENT_INDEX(), &arEvent); }
protected:
    unsigned int AddEvent(unsigned int auiIndex, const void* apEvent);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSLoadedReferenceCollection
{
public:
    void AddReference(TESObjectREFR* apRef);
};

class BGSObjectVisibilityManager
{
public:
    void AddReference(TESObjectREFR& arRef);
};

class NavMeshObstacleManager
{
public:
    void AddObstacleForReference(TESObjectREFR* apRef);
    void OnDoorClose(TESObjectREFR* apRef);
};

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        NONE = 0,
        OPEN = 1
    };
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

namespace TESObjectREFR_Events
{
    void SendObjectLoaded(unsigned int auiFormID, bool abLoaded);
    void SendCellAttachDetach(const NiPointer<TESObjectREFR>& arspRef, bool abAttach);
}

struct ImageSpaceCameraHolder
{
    uint64_t unk000[40];
    NiCamera* pCamera;
};

extern TESBoundObject* pLODClipVolume;
extern TES* tes_2;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_14;
extern bool TES_bLoadingMenuOpen;
struct RenderSettings
{
    uint64_t unk000[108];
    uint32_t uiFlags;
};
extern RenderSettings* pSaveLoadGame_2;
extern ImageSpaceCameraHolder* Main_spWorldRoot;
extern bool BSFadeNode_bFadeEnabled;
extern BGSLoadedReferenceCollection* pLoadedReferenceCollection;
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_41;

// src: PC_PDB_2019 0x1403c39b0
void TESObjectCELL::AttachToWorldRefHelper(const NiPointer<TESObjectREFR>& arspRef, bool abPreLoading) const
{
    if (arspRef->pObjectReference == pLODClipVolume)
    {
        TESWorldSpace* pWorld = BGSTerrainManager_GetLODWorld();
        if (pWorld)
            pWorld->GetTerrainManager(false)->SetClipVolume(arspRef->pExtraList->GetPrimitive(), arspRef->data);
    }
    arspRef->RegisterWithPrecomputedVisibility();

    NiAVObject* p3D = arspRef->Get3D();
    if (p3D)
    {
        if (arspRef->HasParticleAddonFlag())
            TESObjectREFR::AddMasterParticleAddonNodes(p3D->IsNode(), false);

        DoorTeleportData* pTeleport = arspRef->GetTeleport();
        if (pTeleport && pTeleport->pLinkedDoor && (TESObjectCELL*)pTeleport->pLinkedDoor != arspRef->parentCell)
        {
            if (tes_2->IsCellLoaded((TESObjectCELL*)pTeleport->pLinkedDoor, false) && !BSTSingletonSDMBase_pinstanceS_14->IsFileQueuedForCell((TESObjectCELL*)pTeleport->pLinkedDoor, true))
                TESObjectDOOR::AttachTransitionCell(*arspRef);
            else if (!tes_2->IsCellLoaded((TESObjectCELL*)pTeleport->pLinkedDoor, false))
                TESObjectDOOR_RequestTransitionCell((TESObjectCELL*)pTeleport->pLinkedDoor);
        }

        if ((bool)((p3D->uiFlags.m_uFlags >> 14) & 1))
        {
            BSFadeNode* pFade = p3D->IsFadeNode();
            if (pFade)
            {
                if (!abPreLoading)
                {
                    if ((TES_bLoadingMenuOpen || (bool)((pSaveLoadGame_2->uiFlags >> 1) & 1)) && (this != tes_2->GetSkyCell() || !(pFade->uiFlags.m_uFlags & 1)))
                    {
                        pFade->fFadeAlpha = 1.0f;
                        pFade->fCurrentDecalFade = 1.0f;
                        pFade->fCurrentFade = 1.0f;
                        pFade->uiFlags.SetBit(true, 0x2000000000);
                    }
                    else
                    {
                        TESBoundObject* pBase = arspRef->pObjectReference;
                        if (!pBase || pBase->cFormType != 0x22)
                        {
                            pFade->CheckFadeRadius(Main_spWorldRoot->pCamera);
                            if (!arspRef->GetVisibleDistant())
                            {
                                pFade->fCurrentFade = 0.0f;
                                pFade->fCurrentDecalFade = 0.0f;
                                pFade->fFadeAlpha = 1.0f;
                                pFade->uiFlags.SetBit(false, 0x2000000000);
                            }
                        }
                    }
                }
                if (!BSFadeNode_bFadeEnabled)
                    pFade->fCurrentFade = 1.0f;
            }
        }
    }
    else if (!abPreLoading)
    {
        TESObjectREFR* pRef = arspRef;
        if (pRef->cLoadState == 1)
        {
            ModelLoader* pLoader = BSTSingletonSDMBase_pinstanceS_14;
            pLoader->QueueReference(pRef, tes_2->GetCellPriority(this, 0), true);
        }
    }
    if (!abPreLoading && (p3D || arspRef->IsInitiallyDisabled()) && arspRef->TracksLoadEvents())
        TESObjectREFR_Events::SendObjectLoaded(arspRef->iFormID, true);
    if (!abPreLoading)
    {
        if (arspRef->ShouldPlaySound() && arspRef->Get3D())
            arspRef->AttachSound(true);

        TESObjectREFR* pActor = arspRef;
        if (pActor->cFormType == 0x41 ? pActor : 0)
        {
            BGSOnActorAttachEvent attachEvent(pActor->parentCell->GetLocation(), pActor);
            BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(attachEvent);
        }
        TESObjectREFR_Events::SendCellAttachDetach(arspRef, true);
        pLoadedReferenceCollection->AddReference(arspRef);
        BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance().AddReference(*arspRef);
        if (arspRef->IsNavMeshObstacle())
            BSTSingletonSDMBase_pinstanceS_41->AddObstacleForReference(arspRef);
        if (arspRef->pObjectReference->cFormType == 0x20)
        {
            if (BGSOpenCloseForm::GetOpenState(arspRef) == BGSOpenCloseForm::OPEN)
            {
                if (!(arspRef->pObjectReference->cDoorFlags & 0x10))
                    BSTSingletonSDMBase_pinstanceS_41->AddObstacleForReference(arspRef);
            }
            else
                BSTSingletonSDMBase_pinstanceS_41->OnDoorClose(arspRef);
        }
        if (arspRef->IsWater())
            arspRef->AddWaterRefToWaterSystem();
        if (arspRef->GetExtraList()->GetOcclusionShape() && arspRef->parentCell)
            arspRef->parentCell->AttachObjectToMultibounds(arspRef, true, false);
        if (arspRef->HasParticleAddonFlag())
        {
            LoadedRefData* pData = arspRef->pLoadedData;
            if (pData)
                pData->uiFlags |= 0x4000;
        }
        arspRef->AddLight();
    }

    ExtraDataList* pExtra = arspRef->pExtraList;
    ExtraChildList* pList;
    {
        BSReadLockGuard kGuard(&pExtra->kExtraRWLock);
        pList = (ExtraChildList*)pExtra->kExtraList.GetExtraData(0xb3);
    }
    if (pList)
    {
        TESForm* pParent = TESForm::GetFormByNumericID(pList->iParentID);
        TESObjectREFR* pParentRef;
        if (pParent && (pParentRef = pParent->AsReference()) != 0)
        {
            ExtraDataList* pParentList = pParentRef->pExtraList;
            pParentList->AddEnableStateChild(arspRef->GetHandle());
        }
        uint32_t uiCount = pList->uiCount;
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            TESForm* pChild = TESForm::GetFormByNumericID(((pList->uiFlags & 0x80000000) ? &pList->kLocal : pList->pHeap)[i].iFormID);
            TESObjectREFR* pChildRef;
            if (pChild && (pChildRef = pChild->AsReference()) != 0)
                pChildRef->pExtraList->AddActivateRefChild(arspRef);
        }
    }
}
}   // namespace ns_TESObjectCELL_AttachToWorldRefHelper

// @f4 0x1403c4120
namespace ns_TESObjectCELL_AttachObjectToRoom {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);

extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS_2) {
    etMemContextS_2 = id;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class NiNode;
class BSOcclusionShape;
class BSMultiBoundRoom;
class BSPortalGraph;
class ExtraDataList;
class TESObjectREFR;
class TESObjectCELL;

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &rhs) : value(rhs.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class NiAVObject {
public:
  char pad0[0x28];
  NiNode *parent;
  char pad1[0xb0 - 0x30];
  NiPoint3 world;
};

class BSOcclusionShape {
public:
  char pad0[0x10];
  NiPoint3 center;
};

class BSMultiBoundNode {
public:
  long references;
  virtual ~BSMultiBoundNode();
  virtual void DeleteThis();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void Reserved8();
  virtual void Reserved9();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void Reserved18();
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void Reserved43();
  virtual void Reserved44();
  virtual void Reserved45();
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual void Reserved59();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual BSMultiBoundRoom *GetMultiBound();
  virtual bool Test(const NiPoint3 &);
  virtual void Reserved69();
  virtual int Test2(const NiPoint3 &);
};

class TESObjectREFR {
public:
  char pad0[0x10];
  unsigned flags;
  char pad1[0x100 - 0x14];
  ExtraDataList *extra;
  RefHandle GetHandle();
  bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }
};

extern BSOcclusionShape *ExtraDataList_GetOcclusionShape(ExtraDataList *self);
extern void TESObjectREFR_SetMultiBoundRef(TESObjectREFR *self, TESObjectREFR *apRef);
extern void BSMultiBoundRoom_AddOccluder(BSMultiBoundRoom *self, BSOcclusionShape *apOccluder);
extern BSPortalGraph *TESWorldSpace_GetPortalGraph(void *self);
extern NiNode *TESObjectCELL_DynamicNode(const TESObjectCELL *self);
extern void MoveToAlwaysRender_TESObjectCELL_TESObjectREFR_NiAVObject_BSPortalGraph(TESObjectCELL *const apCell, TESObjectREFR *const apRef, NiAVObject *const apChild, BSPortalGraph *const apPortalGraph);
extern bool AttachToPortalInRoom_TESObjectCELL(TESObjectCELL *const apCell, BSMultiBoundNode *const apRoomNode, TESObjectREFR *const apRef, NiAVObject *const apChild, BSPortalGraph *const apPortalGraph);

struct RoomPtr {
  BSMultiBoundNode *ptr;
  RoomPtr() : ptr(0) {}
  ~RoomPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->references))
      ptr->DeleteThis();
  }
  BSMultiBoundNode *operator->() const { return ptr; }
  operator bool() const { return ptr != 0; }
};

struct RoomEntry {
  unsigned key;
  BSMultiBoundNode *value;
  RoomEntry *next;
};

struct RoomTable {
  unsigned pad0[3];
  unsigned capacity;
  unsigned pad1[2];
  RoomEntry *sentinel;
  void *allocator;
  RoomEntry *entries;
  __forceinline RoomEntry *Find(const RefHandle &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key.value, 0);
    RoomEntry *found = 0;
    if (entries) {
      RoomEntry *slot = entries + (size_t(hash) & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == key.value) {
            found = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return found;
  }
  bool Get(const RefHandle &key, RoomPtr &out) const {
    RoomEntry *found = Find(key);
    if (found && found->value) {
      out.ptr = found->value;
      _InterlockedIncrement(&out.ptr->references);
    }
    return found != 0;
  }
};

struct LoadedCellData {
  char pad0[0x60];
  RoomTable rooms;
  char pad1[0x1b8 - 0x60 - sizeof(RoomTable)];
  BSPortalGraph *portalGraph;
};
class TESWorldSpace {
public:
  char pad0[0x168];
  RoomTable *rooms;
};
struct PortalGraphData {
  char pad0[0x38];
  unsigned count;
};

class TESObjectCELL {
public:
  char pad0[0x40];
  unsigned short cellFlags;
  char pad1[0xc8 - 0x42];
  TESWorldSpace *pWorldSpace;
  LoadedCellData *pLoadedData;
  bool AttachObjectToRoom(TESObjectREFR *apRef, NiAVObject *apRef3D,
                          TESObjectREFR *apBoundRef, bool &arFoundRoom,
                          bool aMultipleRoomTest);
};

// src: PC_PDB_2019 0x1403c4120
bool TESObjectCELL::AttachObjectToRoom(TESObjectREFR *apRef, NiAVObject *apRef3D,
                                       TESObjectREFR *apBoundRef,
                                       bool &arFoundRoom,
                                       bool aMultipleRoomTest) {
  MemoryContext context(0x67);
  RoomPtr room;
  RoomTable *table = (cellFlags & 1) ? &pLoadedData->rooms : pWorldSpace->rooms;
  table->Get(apBoundRef->GetHandle(), room);
  bool result = false;
  if (room) {
    if (room->GetMultiBound() && !apBoundRef->IsDeleted()) {
      BSPortalGraph *graph = pLoadedData ? pLoadedData->portalGraph : 0;
      if (!graph)
        graph = (!(cellFlags & 1) && pWorldSpace) ? TESWorldSpace_GetPortalGraph(pWorldSpace) : 0;
      if (aMultipleRoomTest && ((PortalGraphData *)graph)->count &&
          apRef3D->parent != TESObjectCELL_DynamicNode(this)) {
        MoveToAlwaysRender_TESObjectCELL_TESObjectREFR_NiAVObject_BSPortalGraph(this, apRef, apRef3D, graph);
        arFoundRoom = true;
        result = true;
      } else {
        const NiPoint3 &pos = apRef3D->world;
        NiPoint3 center = pos;
        bool bOcc = false;
        if (BSOcclusionShape *occ = ExtraDataList_GetOcclusionShape(apRef->extra)) {
          center = occ->center;
          bOcc = true;
        }
        if (room->Test(center) ||
            (aMultipleRoomTest && room->Test2(pos))) {
          TESObjectREFR_SetMultiBoundRef(apRef, apBoundRef);
          if (aMultipleRoomTest && arFoundRoom &&
              apRef3D->parent != TESObjectCELL_DynamicNode(this)) {
            MoveToAlwaysRender_TESObjectCELL_TESObjectREFR_NiAVObject_BSPortalGraph(this, apRef, apRef3D, graph);
            result = true;
          } else {
            BSMultiBoundRoom *mb = room->GetMultiBound();
            if (bOcc) {
              BSMultiBoundRoom_AddOccluder(mb, ExtraDataList_GetOcclusionShape(apRef->extra));
              result = true;
            } else {
              bool ok = AttachToPortalInRoom_TESObjectCELL(this, room.ptr, apRef, apRef3D, graph);
              arFoundRoom = true;
              result = !(aMultipleRoomTest && !ok);
            }
          }
        }
      }
    }
  }
  return result;
}
}   // namespace ns_TESObjectCELL_AttachObjectToRoom

// @f4 0x1403c7be0
namespace ns_CELLJobs_TransUpdateWithParticlesAndMorphs {
// src: PC_PDB_2019 0x1403c7be0

class NiCamera;
class NiNode;
class TESObjectCELL;
class TESObjectREFR;

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    bool GetBit19() const { return ((Flags >> 19) & 1) != 0; }
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual NiNode* IsNode();
    virtual void V038();
    virtual void V040();
    virtual void V048();
    virtual void V050();
    virtual void V058();
    virtual void V060();
    virtual void V068();
    virtual void V070();
    virtual void V078();
    virtual void V080();
    virtual void V088();
    virtual void V090();
    virtual void V098();
    virtual void V0a0();
    virtual void V0a8();
    virtual void V0b0();
    virtual void V0b8();
    virtual void V0c0();
    virtual void V0c8();
    virtual void V0d0();
    virtual void V0d8();
    virtual void V0e0();
    virtual void V0e8();
    virtual void V0f0();
    virtual void V0f8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual void V170();
    virtual void V178();
    virtual void V180();
    virtual void V188();
    virtual void V190();
    virtual void V198();
    virtual void V1a0();
    virtual void UpdateParticlesAndMorphs(NiUpdateData& arData);
    char pad08[0x108 - 8];
    uint64_t uiFlags;
    bool GetBit14() const { return ((uiFlags >> 14) & 1) != 0; }
};

class NiNode : public NiAVObject
{
};

template <class T> class NiPointer
{
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject kHandle;
    char pad30[0xB8 - 0x30];
    TESObjectCELL* pParentCell;
};

template <class T> class NiPointerRefr
{
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class H> class BSPointerHandle
{
public:
    H kHandle;
};

struct SmartPtr
{
    TESObjectREFR* pObject;
    SmartPtr() : pObject(0) {}

    TESObjectREFR* operator->() const { return pObject; }
    operator TESObjectREFR*() const { return pObject; }
};

struct RefPtr
{
    TESObjectREFR* pObject;
    explicit RefPtr(TESObjectREFR* apObject) : pObject(apObject) {}
    ~RefPtr() { if (pObject) pObject->kHandle.DecRefCount(); }
    TESObjectREFR* operator->() const { return pObject; }
    operator TESObjectREFR*() const { return pObject; }
};
bool ResolveHandle(const unsigned int* phandle, SmartPtr& sp);

class TESObjectCELL
{
public:
    void AttachObjectToMultibounds(TESObjectREFR* apRef, bool abA, bool abB);
};

namespace BSContainer { enum ForEachResult { FER_CONTINUE, FER_STOP }; }

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS_2) { etMemContextS_2 = c; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace CELLJobs
{
    struct AnimatedRefJobData
    {
        NiPointer<NiAVObject> sp3D;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
        float fTime;
        unsigned int uiFlags;
        bool bAllowTransformUpdates;
    };

    struct TransUpdateFunctor
    {
        TransUpdateFunctor(const AnimatedRefJobData& arData, NiUpdateData& arUpdateData) : rData(arData), rUpdateData(arUpdateData) {}
        BSContainer::ForEachResult operator()(NiAVObject* apObject) const;
        const AnimatedRefJobData& rData;
        NiUpdateData& rUpdateData;
    };

    void TransUpdateWithParticlesAndMorphs(const AnimatedRefJobData& arData, NiUpdateData& arUpdateData)
    {
        MemoryContextScope kScope(0x68);
        TransUpdateFunctor fn(arData, arUpdateData);
        fn(fn.rData.sp3D);
        if (arData.sp3D->GetBit14())
        {
            NiNode* pNode = arData.sp3D->IsNode();
            if (pNode && arUpdateData.GetBit19())
            {
                pNode->uiFlags &= ~0x40000000ull;
                if (arData.uiFlags & 0x10000)
                {
                    pNode->UpdateParticlesAndMorphs(arUpdateData);
                    SmartPtr kTmp;
                    ResolveHandle(&arData.hRef.kHandle.uiHandle, kTmp);
                    RefPtr spref(kTmp.pObject);
                    if (spref && spref->pParentCell)
                        spref->pParentCell->AttachObjectToMultibounds(spref, true, false);
                }
            }
        }
    }
}
}   // namespace ns_CELLJobs_TransUpdateWithParticlesAndMorphs

// @f4 0x1403c7e30
namespace ns_CELLJobs_QueueRef {
class NiObjectNET;
class TESObjectREFR;
class HandleManager;
template <class T> class BSSimpleList;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    float Length() const;
    float w;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    char pad08[0x108 - 8];
    uint64_t uiFlags;               // 0x108
    bool GetBit3() const { return ((uiFlags >> 3) & 1) != 0; }
    char pad110[0x1b0 - 0x110];
    int iFadeFrame;                 // 0x1b0
};

class BSFadeNode : public NiAVObject {
};

class NiCameraT {
public:
    char pad00[0xa0];
    NiPoint3 kWorldTranslate;       // 0xa0
};

class BSXFlags {
public:
    static BSXFlags* Find(NiObjectNET* apObject);
    char pad00[0x18];
    int iValue;                     // 0x18
};

template <int A, int B> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class H> class BSPointerHandle : public H {
public:
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class ExtraDataList {
public:
    BSSimpleList<RefHandle>* GetAttachRefChildren() const;
};

struct LOADED_REF_DATA {
    char pad00[0x20];
    unsigned short ucFlags;          // 0x20
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x20 - 8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual ~TESObjectREFR();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V00a();
    virtual void V00b();
    virtual void V00c();
    virtual void V00d();
    virtual void V00e();
    virtual void V00f();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V01a();
    virtual void V01b();
    virtual void V01c();
    virtual void V01d();
    virtual void V01e();
    virtual void V01f();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V02a();
    virtual void V02b();
    virtual void V02c();
    virtual void V02d();
    virtual void V02e();
    virtual void V02f();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V03a();
    virtual void V03b();
    virtual void V03c();
    virtual void V03d();
    virtual void V03e();
    virtual void V03f();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V04a();
    virtual void V04b();
    virtual void V04c();
    virtual void V04d();
    virtual void V04e();
    virtual void V04f();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V05a();
    virtual void V05b();
    virtual void V05c();
    virtual void V05d();
    virtual void V05e();
    virtual void V05f();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V06a();
    virtual void V06b();
    virtual void V06c();
    virtual void V06d();
    virtual void V06e();
    virtual void V06f();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V07a();
    virtual void V07b();
    virtual void V07c();
    virtual void V07d();
    virtual void V07e();
    virtual void V07f();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V08a();
    virtual void V08b();
    virtual NiAVObject* Get3D() const;
    char pad30[0xd0 - 0x30];
    NiPoint3A kLocation;            // 0xd0
    char padE0[0xf0 - 0xe0];
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    char padF8[0x100 - 0xf8];
    ExtraDataList* pExtraList;      // 0x100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject) {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits) {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        } else {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS_2) { etMemContextS_2 = c; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSJobs {
class JobList {
public:
    void AddJob(void (*apJob)(void*), void* apData, const char* apName);
};
}

struct RunAnimationsParams {
    float fDeltaTime;
    float fElapsedTime;
    BSJobs::JobList* pAnimJobList;
    BSJobs::JobList* pPostRenderJobList;
};

NiCameraT* Main_WorldRootCamera();
bool ShouldUpdateAnimatedRef_TESObjectREFR_BSFadeNode(const TESObjectREFR& arRef, BSFadeNode& arFadeNode);
bool ShouldUpdateFadeNode_TESObjectREFR_BSFadeNode(const TESObjectREFR& arRef, BSFadeNode& arFadeNode);
extern const __m128 DirectX_g_XMInfinity;
extern int BSFadeNode_iFadeCounter;
extern SettingT<INISettingCollection> iMinAnimatedRefDelayFrames;
extern SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames;
extern SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames;

inline float Length3(const NiPoint3A& arV)
{
    __m128 V = _mm_load_ps(&arV.x);
    __m128 V1 = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(V1, V1, _MM_SHUFFLE(1, 2, 1, 2));
    V1 = _mm_add_ss(V1, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    V1 = _mm_add_ss(V1, vTemp);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(V1, V1, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(_mm_load_ps((const float*)&DirectX_g_XMInfinity), vLen), vLen));
}

inline float NiPoint3A::Length() const { return Length3(*this); }

inline NiPoint3A operator-(const NiPoint3A& aLhs, const NiPoint3A& aRhs)
{
    NiPoint3A kResult;
    _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_load_ps(&aLhs.x), _mm_load_ps(&aRhs.x)));
    return kResult;
}


namespace CELLJobs {
unsigned int AddJobData(float afTime, RefHandle aHandle, NiAVObject* apNode, bool abFlag);
void UpdateAnimationJob(void* apData);
void PostRenderUpdateJob(void* apData);

// src: PC_PDB_2019 0x1403c7e30
int QueueRef(RefHandle aHandle, const RunAnimationsParams& arParams)
{
    MemoryContextScope kScope(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spref);
    BSFadeNode* pFadeNode = spref ? static_cast<BSFadeNode*>(spref->Get3D()) : 0;
    int iDelay = 1;
    if (pFadeNode && pFadeNode->GetBit3()) {
        if (BSFadeNode_iFadeCounter - pFadeNode->iFadeFrame > 5) {
            NiPoint3A kCamera;
            kCamera = Main_WorldRootCamera()->kWorldTranslate;
            NiPoint3A kDiff = spref->kLocation - kCamera;
            iDelay = (int)kDiff.Length() / 256;
            if (iDelay > iMaxAnimatedRefDelayFrames.uValue.i || iDelay < iMinAnimatedRefDelayFrames.uValue.i)
                iDelay = iDelay > iMaxAnimatedRefDelayFrames.uValue.i ? iMaxAnimatedRefDelayFrames.uValue.i : iMinAnimatedRefDelayFrames.uValue.i;
        }
        bool bAnimated = spref->pLoadedData ? ((spref->pLoadedData->ucFlags >> 7) & 1) != 0 : false;
        if (bAnimated || ShouldUpdateAnimatedRef_TESObjectREFR_BSFadeNode(*spref, *pFadeNode)) {
            NiAVObject* p3D = spref->Get3D();
            if (iDelay > iMaxAnimatedRefPhysicsDelayFrames.uValue.i && p3D) {
                BSXFlags* pFlags = BSXFlags::Find((NiObjectNET*)p3D);
                int iFlags = pFlags ? pFlags->iValue & 2 : 0;
                if (iFlags || spref->pExtraList->GetAttachRefChildren())
                    iDelay = iMaxAnimatedRefPhysicsDelayFrames.uValue.i;
            }
            if (!bAnimated && !ShouldUpdateFadeNode_TESObjectREFR_BSFadeNode(*spref, *pFadeNode))
                pFadeNode = 0;
            unsigned int uiJob = AddJobData(arParams.fElapsedTime, aHandle, pFadeNode, false);
            arParams.pAnimJobList->AddJob(UpdateAnimationJob, (void*)(uintptr_t)uiJob, 0);
            if (pFadeNode) {
                pFadeNode->uiFlags &= ~0x2000000ull;
                arParams.pPostRenderJobList->AddJob(PostRenderUpdateJob, (void*)(uintptr_t)uiJob, 0);
            }
        }
    }
    return iDelay;
}
}
}   // namespace ns_CELLJobs_QueueRef

// @f4 0x1403c9b10
namespace ns_lambda_1aedf1d0_operator_call {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char bUseAttachRefController_uValue_str;
extern unsigned char BSAttachRefController_ms_RTTI[];  // BSAttachRefController::ms_RTTI  // src: PDB 1.10.155

struct TESObjectREFR;
struct NiObjectNET;
struct NiTimeController;
struct NiRTTI;
struct RunAnimationsParams;

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>  // src: PDB 1.10.155
struct BSPointerHandle
{
    int32_t iBits;  // +0x00
};

// TESForm's form-type record.  // src: PDB 1.10.155
struct FormType
{
    char pad00[0x1a];
    uint8_t type;  // +0x1a
};

struct RefVTable
{
    char pad00[8];
    void (*DeleteThis)(void* self);  // +0x08
    char pad10[0x460 - 0x10];
    NiObjectNET* (*Get3D)(TESObjectREFR* self);  // +0x460
};

// BSHandleRefObject  // src: CommonLibF4
struct BSHandleRefObject
{
    RefVTable* vtable;          // +0x00
    volatile long m_uiRefCount; // +0x08

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            vtable->DeleteThis(this);
    }
};

// LOADED_REF_DATA  // src: PDB 1.10.155
struct LoadedRefData
{
    char pad00[0x20];
    uint16_t iFlags;  // +0x20
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    RefVTable* vtbl;             // +0x000
    char pad08[0x18];
    BSHandleRefObject handleRef; // +0x020
    char pad30[0xb0];
    FormType* formType;          // +0x0e0
    char padE8[8];
    LoadedRefData* loadedData;   // +0x0f0
};

// NiTimeController  // src: PDB 1.10.155
struct NiTimeController
{
    char pad00[0x90];
    void** controllerVtable;  // +0x90
};

struct AnimatedRefArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct AnimatedRefEntry
{
    BSPointerHandle* handle;  // +0x00
    void** controller;        // +0x08
};

// BSPointerHandleSmartPointer  // src: PDB 1.10.155
struct SmartPtr
{
    TESObjectREFR* m_pObject;  // +0x00
};

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;         // +0x00
    AnimatedRefArray* allocator; // +0x08
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const BSPointerHandle* handle, SmartPtr* out);
int CELLJobs_QueueRef(const BSPointerHandle& handle, const RunAnimationsParams& params);
NiTimeController* NiObjectNET_GetController(const NiObjectNET* obj, const NiRTTI* type);

// NiPointer<TESObjectREFR>  // src: PDB 1.10.155
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }

    TESObjectREFR* m_pObject;
};

// The RunAnimations callback captures the animated-reference array and its parameters.  // src: PDB 1.10.155
struct AnimationCapture
{
    AnimatedRefArray* arAnimatedRef;  // +0x00
    RunAnimationsParams* params;      // +0x08

    // <lambda_1aedf1d03d8338c274d172aa31ce80ee>::operator()  // src: PC_PDB_2019 0x1403c9b10
    int lambda_1aedf1d0_operator_call(BSPointerHandle* arRemove, bool* abRemove);
};

int AnimationCapture::lambda_1aedf1d0_operator_call(BSPointerHandle* arRemove, bool* abRemove)
{
    if (--arRemove[1].iBits <= 0)
    {
        SmartPtr resolved;
        resolved.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arRemove, &resolved);
        NiPointer spref;
        spref.m_pObject = resolved.m_pObject;
        bool missing = (spref.m_pObject == nullptr);
        TESObjectREFR* ref = spref.m_pObject;
        *abRemove = missing;

        if (!missing && ref != nullptr && ref->formType->type != 40)
        {
            LoadedRefData* loadedData = ref->loadedData;
            unsigned char attachRefCtl = loadedData != nullptr ?
                (unsigned char)((loadedData->iFlags >> 13) & 1) : 0;
            if (attachRefCtl != 0 && bUseAttachRefController_uValue_str != 0)
            {
                NiObjectNET* root = ref->vtbl->Get3D(ref);
                NiTimeController* controller = NiObjectNET_GetController(root, reinterpret_cast<const NiRTTI*>(BSAttachRefController_ms_RTTI));
                if (controller != nullptr)
                {
                    AnimatedRefArray* array = arAnimatedRef;
                    void** controllerVtable = controller->controllerVtable;
                    uint32_t capacity = array->capacity;
                    AllocatorFunctorStorage functor = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, array };
                    uint32_t index = array->AddUninitialized(
                        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 0x10);
                    AnimatedRefEntry* entry = reinterpret_cast<AnimatedRefEntry*>(array->data) + index;
                    if (entry != nullptr)
                    {
                        entry->handle = arRemove;
                        entry->controller = controllerVtable;
                    }
                }
            }
            else
            {
                const RunAnimationsParams* queueParams = params;
                BSPointerHandle handle = arRemove[0];
                arRemove[1].iBits = CELLJobs_QueueRef(handle, *queueParams);
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_1aedf1d0_operator_call

// @f4 0x1403ca2c0
namespace ns_lambda_27a7d64a_operator_call {
namespace BSVisit {
    enum BSVisitControl {
        BSVisit_Continue = 0,
        BSVisit_Stop = 1
    };
}

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) {
        if (arOther.m_pObject)
            arOther.m_pObject->IncRefCount();
        m_pObject = arOther.m_pObject;
    }

    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& arOther) {
        if (m_pObject != arOther.m_pObject) {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = arOther.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class NiAVObject : public NiRefObject {
public:
    virtual ~NiAVObject();
};

class NiNode : public NiAVObject {
public:
    virtual ~NiNode();
    virtual void vfn_01(); virtual void vfn_02(); virtual void vfn_03(); virtual void vfn_04();
    virtual void vfn_05(); virtual void vfn_06(); virtual void vfn_07(); virtual void vfn_08();
    virtual void vfn_09(); virtual void vfn_0a(); virtual void vfn_0b(); virtual void vfn_0c();
    virtual void vfn_0d(); virtual void vfn_0e(); virtual void vfn_0f(); virtual void vfn_10();
    virtual void vfn_11(); virtual void vfn_12(); virtual void vfn_13(); virtual void vfn_14();
    virtual void vfn_15(); virtual void vfn_16(); virtual void vfn_17(); virtual void vfn_18();
    virtual void vfn_19(); virtual void vfn_1a(); virtual void vfn_1b(); virtual void vfn_1c();
    virtual void vfn_1d(); virtual void vfn_1e(); virtual void vfn_1f(); virtual void vfn_20();
    virtual void vfn_21(); virtual void vfn_22(); virtual void vfn_23(); virtual void vfn_24();
    virtual void vfn_25(); virtual void vfn_26(); virtual void vfn_27(); virtual void vfn_28();
    virtual void vfn_29(); virtual void vfn_2a(); virtual void vfn_2b(); virtual void vfn_2c();
    virtual void vfn_2d(); virtual void vfn_2e(); virtual void vfn_2f(); virtual void vfn_30();
    virtual void vfn_31(); virtual void vfn_32(); virtual void vfn_33(); virtual void vfn_34();
    virtual void vfn_35(); virtual void vfn_36(); virtual void vfn_37(); virtual void vfn_38();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
};

class BSGeometry;

class BSFadeNode : public NiNode {
public:
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
    uint64_t unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;
    uint64_t unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
    uint64_t uiFlags;
    uint64_t unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148;
    uint64_t unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198;
    float fCurrentFade;
    float fCurrentFadeTarget;
    uint32_t unk1A8;
    uint32_t unk1AC;
    uint32_t unk1B0;
    float fBoundRadius;
    uint32_t unk1B8;

    void OnVisibleFrameOnly();
};

class BSPortalGraph {
public:
    void AttachAlwaysRenderChild(NiAVObject* apChild);
};

class TESWorldSpace {
public:
    BSPortalGraph* GetPortalGraph();
};

class UI;
extern UI* BSTSingletonSDMBase_pinstanceS_26;

class UI {
public:
    static UI* QInstance() { return BSTSingletonSDMBase_pinstanceS_26; }
    bool GetMenuOpen(const BSFixedString& arName);
};

namespace InterfaceStrings {
    const BSFixedString& QFaderMenu();
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, uint64_t auiData, unsigned int auiSeed);
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFirstFree;
    BSTScatterTableEntry<Key, Value>* pSentinel;
    void* pAllocator;
    BSTScatterTableEntry<Key, Value>* pEntries;

    const BSTScatterTableEntry<Key, Value>* GetAt(const BSTScatterTableEntry<Key, Value>* apEntries, unsigned int auiHash, const Key& arKey) const {
        const BSTScatterTableEntry<Key, Value>* pFound = 0;
        if (apEntries) {
            const BSTScatterTableEntry<Key, Value>* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const BSTScatterTableEntry<Key, Value>* apEntries, unsigned int auiHash, const Key& arKey, Value& arOut) const {
        const BSTScatterTableEntry<Key, Value>* pEntry = GetAt(apEntries, auiHash, arKey);
        bool bFound = (pEntry != 0);
        if (bFound) {
            arOut = pEntry->value;
        }
        return bFound;
    }

    bool GetAt(const Key& arKey, Value& arOut) const {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(arKey), 0);
        return GetAt(pEntries, uiCRC, arKey, arOut);
    }
};

struct CombinedCellGeometryMap {
    uint64_t unk00, unk08, unk10, unk18;
    BSTScatterTable<BSGeometry*, NiPointer<BSFadeNode> >* pMap;

    bool GetClone(BSGeometry* apGeom, NiPointer<BSFadeNode>& arOut) const {
        return pMap->GetAt(apGeom, arOut);
    }
};

struct LOADED_CELL_DATA {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> kCombinedNodes;
    uint64_t unkD8, unkE0, unkE8, unkF0, unkF8, unk100, unk108, unk110;
    uint64_t unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    uint64_t unk158, unk160, unk168, unk170, unk178, unk180;
    CombinedCellGeometryMap* pCombinedData;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0;
    BSPortalGraph* pPortalGraph;
};

class TESObjectCELL : public TESForm {
public:
    uint64_t unk20, unk28, unk30, unk38;
    uint8_t cCellFlags;
    uint8_t unk41;
    uint16_t unk42;
    uint32_t unk44;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;

    BSPortalGraph* GetPortalGraph() const {
        if (pLoadedData && pLoadedData->pPortalGraph)
            return pLoadedData->pPortalGraph;
        if (!(cCellFlags & 1) && pWorldSpace)
            return pWorldSpace->GetPortalGraph();
        return 0;
    }
};

struct FadeVisibilityState {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint32_t uiFlags;

    bool IsFadeDisabled() const {
        return static_cast<bool>((uiFlags >> 1) & 1);
    }
};

extern bool TES_bLoadingMenuOpen;
extern FadeVisibilityState* pSaveLoadGame_2;

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::Add<NiPointer<BSFadeNode>> (0x1403cd3c0),
// defined in-unit as in BSTArray.h so intra-TU alias analysis matches the original TU.
uint32_t BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>* apArray, NiPointer<BSFadeNode> aspItem) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(apArray);
    uint32_t uiIndex = apArray->AddUninitialized(functor, apArray->capacity, sizeof(NiPointer<NiNode>));
    if (uiIndex != 0xffffffffu) {
        NiNode* pNode = aspItem.get();
        if (pNode)
            pNode->IncRefCount();
        NiPointer<NiNode>* pSlot = &reinterpret_cast<NiPointer<NiNode>*>(apArray->data)[uiIndex];
        if (pSlot) {
            pSlot->m_pObject = pNode;
            if (pNode)
                pNode->IncRefCount();
        }
        if (pNode)
            pNode->DecRefCount();
    }
    return uiIndex;
}

struct lambda_27a7d64a6e564e677e0644a5f7a222ad {
    TESObjectCELL* pCell;
    uint32_t unk08;
    uint32_t* unk10;
    NiPointer<NiNode>* pspParent;

    BSVisit::BSVisitControl operator()(BSGeometry* apGeom) const;
};

// src: PC_PDB_2019 0x1403ca2c0
BSVisit::BSVisitControl lambda_27a7d64a6e564e677e0644a5f7a222ad::operator()(BSGeometry* apGeom) const {
    NiPointer<BSFadeNode> spFadeNode;
    pCell->pLoadedData->pCombinedData->GetClone(apGeom, spFadeNode);

    if (*pspParent) {
        (*pspParent)->AttachChild(spFadeNode, true);
    } else {
        pCell->GetPortalGraph()->AttachAlwaysRenderChild(spFadeNode);
    }

    if (!TES_bLoadingMenuOpen && !pSaveLoadGame_2->IsFadeDisabled() && !UI::QInstance()->GetMenuOpen(InterfaceStrings::QFaderMenu())) {
        spFadeNode->fCurrentFade = 0.0f;
        spFadeNode->fCurrentFadeTarget = 0.0f;
        spFadeNode->fBoundRadius = 1.0f;
        spFadeNode->unk1B8 = 0;
        spFadeNode->uiFlags &= ~0x2000000000ULL;
    } else {
        spFadeNode->fBoundRadius = 1.0f;
        spFadeNode->fCurrentFadeTarget = 1.0f;
        spFadeNode->fCurrentFade = 1.0f;
        spFadeNode->uiFlags |= 0x2000000000ULL;
    }

    spFadeNode->OnVisibleFrameOnly();
    BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode(&pCell->pLoadedData->kCombinedNodes, spFadeNode);
    return BSVisit::BSVisit_Continue;
}
}   // namespace ns_lambda_27a7d64a_operator_call

// @f4 0x1403ca960
namespace ns_lambda_40eac6fc_operator_call {
class TESObjectCELL;
class BGSMaterialSwap;
class BGSStaticCollection;
class ExtraDataList;

struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
};

class NiAVObject : public NiRefObject {
public:
  char pad[0x70 - 0x10];
  char local[0x34];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  NiPointer(const NiPointer &o) {
    T *p = o.ptr;
    if (p)
      _InterlockedIncrement(&p->refCount);
    ptr = p;
  }
  ~NiPointer() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      p->DeleteThis();
  }
};

struct BSExtraData {
  char pad[0x18];
  unsigned char value;
};

class TESFormBase {
public:
  virtual ~TESFormBase();
  char pad[0x20];
};
class TESForm {
public:
  char pad[0x1a];
  unsigned char formType;
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  virtual void vfunc01();
  virtual void vfunc02();
  virtual void vfunc03();
  virtual void vfunc04();
  virtual void vfunc05();
  virtual void vfunc06();
  virtual void vfunc07();
  virtual void vfunc08();
  virtual void vfunc09();
  virtual void vfunc0a();
  virtual void vfunc0b();
  virtual void vfunc0c();
  virtual void vfunc0d();
  virtual void vfunc0e();
  virtual void vfunc0f();
  virtual void vfunc10();
  virtual void vfunc11();
  virtual void vfunc12();
  virtual void vfunc13();
  virtual void vfunc14();
  virtual void vfunc15();
  virtual void vfunc16();
  virtual void vfunc17();
  virtual void vfunc18();
  virtual void vfunc19();
  virtual void vfunc1a();
  virtual void vfunc1b();
  virtual void vfunc1c();
  virtual void vfunc1d();
  virtual void vfunc1e();
  virtual void vfunc1f();
  virtual void vfunc20();
  virtual void vfunc21();
  virtual void vfunc22();
  virtual void vfunc23();
  virtual void vfunc24();
  virtual void vfunc25();
  virtual void vfunc26();
  virtual void vfunc27();
  virtual void vfunc28();
  virtual void vfunc29();
  virtual void vfunc2a();
  virtual void vfunc2b();
  virtual void vfunc2c();
  virtual void vfunc2d();
  virtual void vfunc2e();
  virtual void vfunc2f();
  virtual void vfunc30();
  virtual void vfunc31();
  virtual void vfunc32();
  virtual void vfunc33();
  virtual void vfunc34();
  virtual void vfunc35();
  virtual void vfunc36();
  virtual void vfunc37();
  virtual void vfunc38();
  virtual void vfunc39();
  virtual void vfunc3a();
  virtual void vfunc3b();
  virtual void vfunc3c();
  virtual void vfunc3d();
  virtual void vfunc3e();
  virtual void vfunc3f();
  virtual void vfunc40();
  virtual void vfunc41();
  virtual void vfunc42();
  virtual void vfunc43();
  virtual void vfunc44();
  virtual void vfunc45();
  virtual void vfunc46();
  virtual void vfunc47();
  virtual void vfunc48();
  virtual void vfunc49();
  virtual void vfunc4a();
  virtual void vfunc4b();
  virtual void vfunc4c();
  virtual void vfunc4d();
  virtual void vfunc4e();
  virtual void vfunc4f();
  virtual void vfunc50();
  virtual void vfunc51();
  virtual void vfunc52();
  virtual void vfunc53();
  virtual void vfunc54();
  virtual void vfunc55();
  virtual void vfunc56();
  virtual void vfunc57();
  virtual void vfunc58();
  virtual void vfunc59();
  virtual void vfunc5a();
  virtual void vfunc5b();
  virtual void vfunc5c();
  virtual void vfunc5d();
  virtual void vfunc5e();
  virtual void vfunc5f();
  virtual void vfunc60();
  virtual void vfunc61();
  virtual void vfunc62();
  virtual void vfunc63();
  virtual void vfunc64();
  virtual void vfunc65();
  virtual void vfunc66();
  virtual void vfunc67();
  virtual void vfunc68();
  virtual void vfunc69();
  virtual void vfunc6a();
  virtual void vfunc6b();
  virtual void vfunc6c();
  virtual void vfunc6d();
  virtual void vfunc6e();
  virtual void vfunc6f();
  virtual void vfunc70();
  virtual void vfunc71();
  virtual void vfunc72();
  virtual void vfunc73();
  virtual void vfunc74();
  virtual void vfunc75();
  virtual void vfunc76();
  virtual void vfunc77();
  virtual void vfunc78();
  virtual void vfunc79();
  virtual void vfunc7a();
  virtual void vfunc7b();
  virtual void vfunc7c();
  virtual void vfunc7d();
  virtual void vfunc7e();
  virtual void vfunc7f();
  virtual void vfunc80();
  virtual void vfunc81();
  virtual void vfunc82();
  virtual void vfunc83();
  virtual void vfunc84();
  virtual void vfunc85();
  virtual void vfunc86();
  virtual void vfunc87();
  virtual void SetState88(unsigned, bool);
  virtual void vfunc89();
  virtual void vfunc8a();
  virtual void vfunc8b();
  virtual NiAVObject *Get3D();
  char pad0[0x8];
  unsigned flags;
  bool Is4() const { return (flags >> 4) & 1; }
  unsigned formID;
  char pad1[0xe0 - 0x18];
  TESForm *baseForm;
  char pad2[0x100 - 0xe8];
  ExtraDataList *extra;
};

struct LandData {
  unsigned char flags;
};
class TESObjectLAND : public TESFormBase {
public:
  LandData data;
};
struct NoOpPreviousValueFunctor {};
struct ScatterTable {
  char pad[0x20];
  void *entries;
};
struct KeyData {
  char pad[0x20];
  ScatterTable table;
};
struct Arena {};
struct CollectedObjectData {
  char pad[0x40];
  Arena arena;
};
struct BTEntry {
  unsigned key;
  CollectedObjectData *value;
};
struct BTNode {
  BTEntry entries[10];
  BTNode *children[11];
  unsigned count;
};
struct BTree {
  char pad[0x10];
  BTNode *root;
};

extern bool TESObjectREFR_CanCollectObject(TESObjectREFR const *self);
extern unsigned TESObjectCELL_CalcCollectedObjectKeyForRef(TESObjectCELL *self, TESObjectREFR const &arRef, void *arMap);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
extern bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(void *self, void *apTable, unsigned auiHashValue, unsigned const &aKey, unsigned const &aValue, NoOpPreviousValueFunctor &h);
extern void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(void *self);
extern void *BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve(void *self);
extern CollectedObjectData *CollectedObjectData_ctor(void *self);
extern float TESObjectREFR_GetScale(TESObjectREFR const *self);
extern void BGSStaticCollection_CreateClone(BGSStaticCollection *self, NiPointer<NiAVObject> &arOut, void *arProcess, bool abMergeShapes, bool abLOD);
extern void NiAVObject_SetLocalTransform(NiAVObject *self, void const *arTrans);
extern void NiAVObject_Update(NiAVObject *self, void *arData);
extern void BSTScatterTableBase_dtor_BGSGrassManager_2(void *self);
extern void BSTScatterTableBase_dtor_BGSGrassManager(void *self);
extern BGSMaterialSwap *ExtraDataList_GetMaterialSwap(ExtraDataList const *self);
extern void BGSModelMaterialSwap_Apply(NiAVObject *ap3D, BGSMaterialSwap const *apSwap, float a, float b, void *task);
extern BSExtraData *TESObjectREFR_GetExtraData(TESObjectREFR const *self, unsigned char aType);
extern void BSShaderUtil_SetEditorAlphaTestRef(NiAVObject *apRoot, unsigned short ausTestRef);
extern void BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55(NiAVObject *root, void *functor);
extern TESObjectLAND *TESObjectCELL_GetLand(TESObjectCELL *self);
extern void *BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(void *self);
extern bool BSTBTreePolicy_SetAtImpl_u_int_CollectedObjectData(void *self, unsigned const &arKey, CollectedObjectData *const &arValue);
extern const float real_7f7fffff;
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
extern char BSTScatterTableKernel_deadbeef_38;
extern char BSTScatterTableKernel_deadbeef_39;

struct CloneTableA {
  unsigned f0;
  unsigned f4;
  unsigned f8;
  unsigned fc;
  void *sentinel;
  void *alloc;
  void *entries;
  void *tail;
  CloneTableA() : f4(0), f8(0), fc(0), sentinel(&BSTScatterTableKernel_deadbeef_38), entries(0) {}
  ~CloneTableA() { BSTScatterTableBase_dtor_BGSGrassManager(this); }
};
struct CloneTableB {
  unsigned f0;
  unsigned f4;
  unsigned f8;
  unsigned fc;
  void *sentinel;
  void *alloc;
  void *entries;
  CloneTableB() : f4(0), f8(0), fc(0), sentinel(&BSTScatterTableKernel_deadbeef_39), entries(0) {}
  ~CloneTableB() { BSTScatterTableBase_dtor_BGSGrassManager_2(this); }
};
struct CloningProcess {
  void *pad;
  CloneTableA a;
  CloneTableB b;
  unsigned g;
  unsigned char h;
  NiPoint3 scale;
  CloningProcess(float s) : g(NiObjectNET_ms_eCopyType), h(NiObjectNET_ms_cAppendCharacter) {
    scale.z = s;
    scale.y = s;
    scale.x = s;
  }
};
struct UpdateData {
  float time;
  void *p8;
  void *p10;
  unsigned d18;
};
struct PobjFunctor {
  CollectedObjectData **ppData;
};


class lambda_40eac6fc85b88dcc6c01940b4d9ba373 {
public:
  TESObjectCELL *cell;
  void *map;
  KeyData **pKeys;
  BTree *tree;
  void *arena;
  int operator()(TESObjectREFR *apRef) const;
};

static __forceinline bool FindData(BTree *t, unsigned key, CollectedObjectData *&out) {
  BTNode *node = t->root;
  while (node) {
    unsigned count = node->count;
    unsigned lo = 0, hi = count;
    while (lo < hi) {
      unsigned mid = (lo + hi) >> 1;
      if (key <= node->entries[mid].key)
        hi = mid;
      else
        lo = mid + 1;
    }
    if (hi < count && node->entries[hi].key == key) {
      out = node->entries[hi].value;
      return true;
    }
    node = node->children[hi];
  }
  return false;
}

static __forceinline unsigned HashOf(unsigned id) {
  unsigned crc;
  BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, id, 0);
  return crc;
}

// src: PC_PDB_2019 0x1403ca960
int lambda_40eac6fc85b88dcc6c01940b4d9ba373::operator()(TESObjectREFR *apRef) const {
  if (apRef && TESObjectREFR_CanCollectObject(apRef)) {
    unsigned uikey = TESObjectCELL_CalcCollectedObjectKeyForRef(cell, *apRef, map);
    ScatterTable &table = (*pKeys)->table;
    unsigned formId = apRef->formID;
    unsigned crc = HashOf(formId);
    NoOpPreviousValueFunctor noop;
    while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(&table, table.entries, crc, formId, uikey, noop))
      BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(&table);
    CollectedObjectData *pobjdata;
    if (!FindData(tree, uikey, pobjdata)) {
      void *p = BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve(arena);
      pobjdata = p ? CollectedObjectData_ctor(p) : 0;
    }
    NiPointer<NiAVObject> spref3D(apRef->Get3D());
    if (apRef->baseForm->formType == 0x25) {
      CloningProcess cloneData(TESObjectREFR_GetScale(apRef));
      BGSStaticCollection_CreateClone((BGSStaticCollection *)apRef->baseForm, spref3D, &cloneData, false, false);
      if (spref3D.ptr) {
        UpdateData ud;
        ud.time = 0.0f;
        ud.p8 = 0;
        ud.p10 = 0;
        ud.d18 = 0;
        NiAVObject_SetLocalTransform(spref3D.ptr, apRef->Get3D()->local);
        NiAVObject_Update(spref3D.ptr, &ud);
      }
    }
    if (BGSMaterialSwap *swap = ExtraDataList_GetMaterialSwap(apRef->extra)) {
      BGSModelMaterialSwap_Apply(spref3D.ptr, swap, real_7f7fffff, real_7f7fffff, 0);
      if (BSExtraData *e = TESObjectREFR_GetExtraData(apRef, 0x9a))
        BSShaderUtil_SetEditorAlphaTestRef(spref3D.ptr, e->value);
    }
    PobjFunctor f = {&pobjdata};
    BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55(spref3D.ptr, &f);
    if (!apRef->Is4() || !TESObjectCELL_GetLand(cell) ||
        !&TESObjectCELL_GetLand(cell)->data ||
        !(TESObjectCELL_GetLand(cell)->data.flags & 0x20)) {
      if (void *slot = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(&pobjdata->arena)) {
        *(NiAVObject **)slot = spref3D.ptr;
        new (slot) NiPointer<NiAVObject>(spref3D);
      }
    }
    BSTBTreePolicy_SetAtImpl_u_int_CollectedObjectData(tree, uikey, pobjdata);
    apRef->SetState88(0, true);
  }
  return 1;
}
}   // namespace ns_lambda_40eac6fc_operator_call

// @f4 0x1403cd3c0
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class BSMultiBoundRoom : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Arg>
    unsigned int Add(Arg aP0);

};

// src: PC_PDB_2019 0x1403cd3c0
template <>
template <>
unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom> >(NiPointer<BSMultiBoundRoom> aP0)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != 0xFFFFFFFF)
    {
        NiPointer<NiAVObject> item(aP0);
        new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode

// @f4 0x1403cd810
namespace ns_BSTArray_ConditionalRemove_lambda_0a52b60d_bool {
// src: PC_PDB_2019 0x1403cd810
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Shared/TESForms/World/TESObjectCELL.cpp):
// walks the references, asks the functor about each one and takes out every one it marks for deletion.

class TESObjectREFR;

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CellReferenceRemoveFunctor;

// src: PC_PDB_2019 (<lambda_0a52b60d259b96c7ed2f6c50156a8cdb>::operator(), TESObjectCELL.cpp)
BSContainer::ForEachResult lambda_0a52b60d_operator_call(const CellReferenceRemoveFunctor* apFunctor, NiPointer<TESObjectREFR>& arRef,
                                         bool& abShouldDelete);

// The lambda of TESObjectCELL.cpp handed to ConditionalRemove.
struct CellReferenceRemoveFunctor
{
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& arRef, bool& abShouldDelete) const
    {
        return lambda_0a52b60d_operator_call(this, arRef, abShouldDelete);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bshouldDelete = false;
            result = aFunctor(*it, bshouldDelete);
            if (bshouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::ConditionalRemove<CellReferenceRemoveFunctor>(
    const CellReferenceRemoveFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_0a52b60d_bool

// @f4 0x1403ce530
namespace ns_BSTArray_ForEach_TESObjectCELL_IDecalRefFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    void DecRefCount() { kHandleRef.DecRefCount(); }

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer (bound in the shared symbol map under
// another name; returns the reference with a count taken)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, TESObjectREFR*& arpRef);

class TESObjectCELL {
public:
    // Visits the decal references of a cell.  src: PC_PDB_2019 (class name).  Reasoned virtual function.
    struct IDecalRefFunctor {
        virtual ~IDecalRefFunctor();
        virtual BSContainer::ForEachResult Visit(TESObjectREFR* apRef);

        BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& arHandle)
        {
            TESObjectREFR* pLookup = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, pLookup);
            NiPointer<TESObjectREFR> spRef(pLookup, NiPointer<TESObjectREFR>::Adopt());
            return Visit(spRef);
        }
    };
};

// src: PC_PDB_2019 0x1403ce530
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto&& current = begin();
    auto&& last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>::ForEach(TESObjectCELL::IDecalRefFunctor&);
}   // namespace ns_BSTArray_ForEach_TESObjectCELL_IDecalRefFunctor

// @f4 0x1403cf060
namespace ns_NiNode_ForEachChild_lambda_838016af {
// src: PDB 1.10.155 (function name and parameter name, written under ForEachChild)
// src: PDB 1.10.155 (class, member, method, enumerator and template argument names, bases, virtual slots and
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiRTTI;
class TESObjectCELL;
class TESWorldSpace;
struct LOADED_CELL_DATA;
struct LOADED_REF_DATA;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and operator->)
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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (members, the destructor, GetSize, GetAt and its parameter)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39 with their parameters; the IsNode
// overload pair in descending slot order)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

// src: PDB 1.10.155 (base, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

private:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

class BSFixedString;

// src: PDB 1.10.155 (base, virtual slots 40 to 57 with their parameters, members m_pkParent, m_uFlags and
// fFadeAmount; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x8];
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char unknown11d[0x3];
};

// src: PDB 1.10.155 (base, the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName();

private:
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (bases, the nested CELL_CULL_NODE enumeration with its enumerators, members sCellFlags,
// pWorldSpace and pLoadedData; the size, 0xf0)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    enum CELL_CULL_NODE
    {
        CCN_ACTOR = 0,
        CCN_MARKER = 1,
        CCN_LAND = 2,
        CCN_STATIC = 3,
        CCN_DYNAMIC = 4,
        CCN_OCCLUSION_PLANE = 5,
        CCN_PORTAL = 6,
        CCN_MULTIBOUND = 7,
        CCN_COLLISION = 8,
        CCN_LIGHT_MARKER = 9,
        CCN_SOUND_MARKER = 10,
        CCN_WATER = 11,
        NUM_CCN = 12
    };

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned char unknown042[0x86];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unknown0d8[0x18];
};

// src: PDB 1.10.155 (bases, members pParentCell and pLoadedData, FindReferenceFor3D and its parameter; the size,
// 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);

private:
    unsigned char unknown030[0x88];

public:
    TESObjectCELL* pParentCell;
    unsigned char unknown0c0[0x30];
    LOADED_REF_DATA* pLoadedData;
    unsigned char unknown0f8[0x18];
};

// src: PDB 1.10.155 (class lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff: captures; its call operator and its parameter)
// The inner lambda of CullChildrenOfMultibounds, written as the closure the compiler generates (its captures);
// its call operator runs at its own address, reached here through its map name ProcessReference (the parameter
// names are ours). The closure type below is the PDB's lambda type for that instance with its function scope
// dropped, as the map spells it.
class lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff
{
public:
    void operator()(TESObjectREFR* apRef) const;

    TESObjectCELL::CELL_CULL_NODE& aeAsProxyForNode;
    bool& abCull;
};

void ProcessReference(void* apFunctor, void* apRef);

// src: PDB 1.10.155 (class lambda_2d4453cd76f123c175bf7590ea924d6b: capture, constructor and call operator with its parameter)
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda nested in the outer lambda of CullChildrenOfMultibounds, written as the closure the compiler
// generates (its capture, its constructor and its call operator); the closure's name is the PDB's lambda name
// with its function scope dropped, and its call operator's parameter name is the PDB's.
class lambda_2d4453cd76f123c175bf7590ea924d6b
{
public:
    lambda_2d4453cd76f123c175bf7590ea924d6b(lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff& _FnShowHideRef)
        : fnShowHideRef(_FnShowHideRef)
    {
    }

    BSContainer::ForEachResult operator()(NiAVObject* apObjRoot) const
    {
        if (TESObjectREFR* apRef = TESObjectREFR::FindReferenceFor3D(apObjRoot))
        {
            NiPointer<TESObjectREFR> spRef(apRef);
            ProcessReference(&fnShowHideRef, apRef);
        }
        return BSContainer::Continue;
    }

    lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff& fnShowHideRef;
};

// src: PDB 1.10.155 (class lambda_838016aff36c66bc8d94084289796761: capture, constructor and call operator with its parameter)
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The outer lambda of CullChildrenOfMultibounds, written as the closure the compiler generates (its capture, its
// constructor and its call operator); the closure's name is the PDB's lambda name with its function scope
// dropped, and its call operator's parameter name is the PDB's.
class lambda_838016aff36c66bc8d94084289796761
{
public:
    lambda_838016aff36c66bc8d94084289796761(lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff& _FnShowHideRef)
        : fnShowHideRef(_FnShowHideRef)
    {
    }

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const;

    lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff& fnShowHideRef;
};

// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters (overload pairs in descending slot
// order); the size, 0x140). The instance over the lambda type that the shared map does not name is declared as
// the FUN_ overload below.
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    BSContainer::ForEachResult ForEachChild(const lambda_838016aff36c66bc8d94084289796761& aFunctor) const;
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_2d4453cd(const lambda_2d4453cd76f123c175bf7590ea924d6b& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

BSContainer::ForEachResult lambda_838016aff36c66bc8d94084289796761::operator()(NiAVObject* apChild) const
{
    if (apChild && apChild->IsNode())
        apChild->IsNode()->NiNode_ForEachChild_lambda_2d4453cd(lambda_2d4453cd76f123c175bf7590ea924d6b(fnShowHideRef));
    return BSContainer::Continue;
}

// NiNode::ForEachChild<lambda_2d4453cd76f123c175bf7590ea924d6b> (src: PDB 1.10.155, with its parameter aFunctor)
// The nested instance over the nested lambda type that the shared map does not name, written as its FUN_
// overload; the body is the template's: each child of the node is passed to the functor while it answers
// Continue, and its last answer is returned.
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_2d4453cd(const lambda_2d4453cd76f123c175bf7590ea924d6b& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int uiIndex = 0; result == BSContainer::Continue && uiIndex < m_kChildren.GetSize(); ++uiIndex)
    {
        NiAVObject* apChild = m_kChildren.GetAt(uiIndex);
        if (apChild)
            result = aFunctor(apChild);
    }
    return result;
}

// NiNode::ForEachChild<lambda_838016aff36c66bc8d94084289796761> (src: PDB 1.10.155, with its parameter aFunctor)
// The instance is written as its FUN_ overload; the body is the template's: each child of the node is passed to
// the functor while it answers Continue, and its last answer is returned.
BSContainer::ForEachResult NiNode::ForEachChild(const lambda_838016aff36c66bc8d94084289796761& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int uiIndex = 0; result == BSContainer::Continue && uiIndex < m_kChildren.GetSize(); ++uiIndex)
    {
        NiAVObject* apChild = m_kChildren.GetAt(uiIndex);
        if (apChild)
            result = aFunctor(apChild);
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_838016af

// @f4 0x1403cf570
namespace ns_TESObjectCELL_ForEachCombinedRef_lambda_30bdec80 {
// src: PC_PDB_2019 0x1403cf570
// TESObjectCELL::ForEachCombinedRef<lambda> (lambda template -> FUN_ name, functor struct).

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BSExtraData;
class TESObjectREFR;

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    void* pFlags;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char aeType) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    uint32_t uiRefCount;
    BaseExtraList ExtraData;               // +0x08
    mutable BSReadWriteLock ExtraRWLock;   // +0x20
};

// Scatter-table entry: key + next chain (next == null -> empty slot).
struct CombinedRefEntry {
    TESObjectREFR* pRef;
    CombinedRefEntry* pNext;
};

struct CombinedRefTable {
    uint32_t uiPad00;
    uint32_t uiPad04;
    uint32_t uiPad08;
    uint32_t uiSize;            // +0x0c
    uint32_t uiFree;            // +0x10
    uint32_t uiLastFree;        // +0x14
    CombinedRefEntry* pSentinel; // +0x18
    void* pAllocPad20;          // +0x20
    CombinedRefEntry* pTable;   // +0x28

    struct const_iterator {
        const_iterator() : pCur(nullptr), pEnd(nullptr) {}
        const_iterator(CombinedRefEntry* p, CombinedRefEntry* e) : pCur(p), pEnd(e) { Advance(); }
        static bool IsEmpty(const CombinedRefEntry* p, const CombinedRefEntry* e) { return p < e && !p->pNext; }
        void Advance() {
            while (IsEmpty(pCur, pEnd)) ++pCur;
        }
        const_iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(CombinedRefEntry* o) const { return pCur != o; }
        CombinedRefEntry& operator*() const { return *pCur; }
        CombinedRefEntry* pCur;
        CombinedRefEntry* pEnd;
    };
    const_iterator begin() const {
        const_iterator it;
        if (pTable) {
            it.pCur = pTable;
            it.pEnd = pTable + uiSize;
            it.Advance();
        }
        return it;
    }
    CombinedRefEntry* end() const {
        CombinedRefEntry* p = nullptr;
        if (pTable) p = pTable + uiSize;
        return p;
    }
};

class ExtraCombinedRefs {
public:
    void* pVtbl;
    BSExtraData* pNext;
    uint8_t ucType;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    CombinedRefTable Refs;      // +0x60
};

class BGSObjectVisibilityManager {
public:
    void RemoveReference(TESObjectREFR& arRef);
};

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

extern bool bUseCombinedObjects_uValue_str;

struct ForEachCombinedRefFunctor {
    void operator()(TESObjectREFR* apRef) const {
        BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance().RemoveReference(*apRef);
    }
};

class TESObjectCELL {
public:
    void ForEachCombinedRef(const ForEachCombinedRefFunctor& arFunctor) const;

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    ExtraDataList* spExtraList;   // +0x48
};

void TESObjectCELL::ForEachCombinedRef(const ForEachCombinedRefFunctor& arFunctor) const {
    if (bUseCombinedObjects_uValue_str) {
        ExtraCombinedRefs* pExtra = reinterpret_cast<ExtraCombinedRefs*>(spExtraList->GetByType(0xc5));
        const CombinedRefTable* pRefs = pExtra ? &pExtra->Refs : nullptr;
        if (pRefs) {
            CombinedRefTable::const_iterator it = pRefs->begin();
            CombinedRefEntry* pEnd = pRefs->end();
            for (; it != pEnd; ++it) {
                arFunctor((*it).pRef);
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_ForEachCombinedRef_lambda_30bdec80

// @f4 0x1403cf660
namespace ns_TESObjectCELL_ForEachCombinedRef_lambda_b622a7c2 {
// src: PC_PDB_2019 0x1403cf660
// TESObjectCELL::ForEachCombinedRef<lambda> (lambda template -> FUN_ name, functor struct).

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BSExtraData;
class TESObjectREFR;

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    void* pFlags;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char aeType) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    uint32_t uiRefCount;
    BaseExtraList ExtraData;               // +0x08
    mutable BSReadWriteLock ExtraRWLock;   // +0x20
};

// Scatter-table entry: key + next chain (next == null -> empty slot).
struct CombinedRefEntry {
    TESObjectREFR* pRef;
    CombinedRefEntry* pNext;
};

struct CombinedRefTable {
    uint32_t uiPad00;
    uint32_t uiPad04;
    uint32_t uiPad08;
    uint32_t uiSize;            // +0x0c
    uint32_t uiFree;            // +0x10
    uint32_t uiLastFree;        // +0x14
    CombinedRefEntry* pSentinel; // +0x18
    void* pAllocPad20;          // +0x20
    CombinedRefEntry* pTable;   // +0x28

    struct const_iterator {
        const_iterator() : pCur(nullptr), pEnd(nullptr) {}
        const_iterator(CombinedRefEntry* p, CombinedRefEntry* e) : pCur(p), pEnd(e) { Advance(); }
        static bool IsEmpty(const CombinedRefEntry* p, const CombinedRefEntry* e) { return p < e && !p->pNext; }
        void Advance() {
            while (IsEmpty(pCur, pEnd)) ++pCur;
        }
        const_iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(CombinedRefEntry* o) const { return pCur != o; }
        CombinedRefEntry& operator*() const { return *pCur; }
        CombinedRefEntry* pCur;
        CombinedRefEntry* pEnd;
    };
    const_iterator begin() const {
        const_iterator it;
        if (pTable) {
            it.pCur = pTable;
            it.pEnd = pTable + uiSize;
            it.Advance();
        }
        return it;
    }
    CombinedRefEntry* end() const {
        CombinedRefEntry* p = nullptr;
        if (pTable) p = pTable + uiSize;
        return p;
    }
};

class ExtraCombinedRefs {
public:
    void* pVtbl;
    BSExtraData* pNext;
    uint8_t ucType;
    void* pUnknown18[9];        // +0x18..+0x60
    CombinedRefTable Refs;      // +0x60
};

class BGSObjectVisibilityManager {
public:
    void AddReference(TESObjectREFR& arRef);
};

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

extern bool bUseCombinedObjects_uValue_str;

struct ForEachCombinedRefFunctor {
    void operator()(TESObjectREFR* apRef) const {
        BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance().AddReference(*apRef);
    }
};

class TESObjectCELL {
public:
    void ForEachCombinedRef(const ForEachCombinedRefFunctor& arFunctor) const;

    void* pUnknown00[9];
    ExtraDataList* spExtraList;   // +0x48
};

void TESObjectCELL::ForEachCombinedRef(const ForEachCombinedRefFunctor& arFunctor) const {
    if (bUseCombinedObjects_uValue_str) {
        ExtraCombinedRefs* pExtra = reinterpret_cast<ExtraCombinedRefs*>(spExtraList->GetByType(0xc5));
        const CombinedRefTable* pRefs = pExtra ? &pExtra->Refs : nullptr;
        if (pRefs) {
            CombinedRefTable::const_iterator it = pRefs->begin();
            CombinedRefEntry* pEnd = pRefs->end();
            for (; it != pEnd; ++it) {
                arFunctor((*it).pRef);
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_ForEachCombinedRef_lambda_b622a7c2

// @f4 0x1403cfed0
namespace ns_TESObjectCELL_ForEachReference_BSContainer_ForEachResult_NiPointer_TESObjectREFR {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T& operator[](uint32_t auiIndex) { T* p = static_cast<T*>(data);
        return *(p + auiIndex); }
    __forceinline const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class TESFullName {
public:
    virtual ~TESFullName();
    void* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    uint8_t unk47;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    uint32_t unk64;
    void* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    void* spAutoWater;
    uint8_t WaterSet[0x30];
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    void* pLoadedData;
    void* pLightingTemplate;
    void* hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;

    template <class TFunc>
    BSContainer::ForEachResult ForEachReference(TFunc& aFunc);
};

// src: PC_PDB_2019 0x1403cfed0
template <>
BSContainer::ForEachResult TESObjectCELL::ForEachReference<BSContainer::ForEachResult(NiPointer<TESObjectREFR>&)>(
    BSContainer::ForEachResult (&aFunc)(NiPointer<TESObjectREFR>&))
{
    BSAutoLock<BSSpinLock> lock(kSpinLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (int32_t i = static_cast<int32_t>(ReferencesA.QSize()) - 1; i >= 0 && result == BSContainer::kContinue; --i) {
        result = aFunc(ReferencesA[static_cast<uint32_t>(i)]);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_BSContainer_ForEachResult_NiPointer_TESObjectREFR

// @f4 0x1403d0140
namespace ns_TESObjectCELL_ForEachReference_lambda_40eac6fc {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int lambda_40eac6fc_operator_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_lambda_40eac6fc(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = lambda_40eac6fc_operator_call(context, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_40eac6fc

// @f4 0x1403d01e0
namespace ns_TESObjectCELL_ForEachReference_lambda_47e2fdd8 {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int lambda_47e2fdd8_operator_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_lambda_47e2fdd8(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = lambda_47e2fdd8_operator_call(context, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_47e2fdd8

// @f4 0x1403d0280
namespace ns_TESObjectCELL_ForEachReference_lambda_e34f493e {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int lambda_e34f493e_operator_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_lambda_e34f493e(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = lambda_e34f493e_operator_call(context, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_e34f493e

// @f4 0x1403d05e0
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d3d174a3 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct Entry;
void* BSXFlags_ctor_void(void* memory);

struct Map_1403d05e0
{
    Entry** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry* NiExtraDataContainer_GetOrCreate_lambda_d3d174a3(const void* key);
};

int NiExtraDataContainer_FindIndex(Map_1403d05e0* map, const void* key);
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(Map_1403d05e0* map, Entry* entry);
void NiExtraDataContainer_CheckLargeSize(Map_1403d05e0* map);

Entry* Map_1403d05e0::NiExtraDataContainer_GetOrCreate_lambda_d3d174a3(const void* key)
{
    BSAutoWriteLock locker(&lock);
    Entry* result;
    int index = NiExtraDataContainer_FindIndex(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry*)BSXFlags_ctor_void(memory) : 0;
        if (result) {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d3d174a3

// @f4 0x1403d4b20
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A pointer that holds a reference to a Gamebryo object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    T* object;
};

// src: PC_PDB_2019 (class name)
class BSTriShape : public NiRefObject {
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1403d4b20
template <>
BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1403d8db0
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Clear {
// src: PC_PDB_2019 0x1403d8db0

class NiAVObject;
class BSTriShape;
class ScrapHeap;

template<class T>
class NiPointer;

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void Deallocate(void* apBlock) const;
};

template<class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T Items[N];
        Page* pNext;
    };

    ~BSTObjectArena();

    inline void FreeHeadPage(bool abFreeMemory)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = pNext->Items;
        }
        if (abFreeMemory) {
            Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNext;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

struct ChunkQueue {
    uint64_t pad0[8];
    ~ChunkQueue();
};

struct CollectedObjectData {
    BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32> triShapes;
    BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> objects;
    ChunkQueue leafAnimNodes;
};

void BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Clear(BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>* arena, bool abFreeMemory)
{
    while (arena->Size != 0) {
        arena->pCurrHeadPos->~CollectedObjectData();
        arena->pCurrHeadPos += 1;
        if (arena->pCurrHeadPos >= arena->pHead->Items + 64) {
            arena->FreeHeadPage(abFreeMemory);
        }
        --arena->Size;
    }
    while (arena->pHead != 0) {
        arena->FreeHeadPage(abFreeMemory);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    if (abFreeMemory) {
        while (arena->pAvail != 0) {
            BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>::Page* pNext = arena->pAvail->pNext;
            arena->Deallocate(arena->pAvail);
            arena->pAvail = pNext;
        }
    }
}
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Clear

// @f4 0x1403de4c0
namespace ns_NiTArray_SetSize_TESObjectCELL {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x1403de4c0
template <>
void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<NiAVObject>(0)) {
                base[i] = NiPointer<NiAVObject>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<NiAVObject>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<NiAVObject> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<NiAVObject>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<NiAVObject> >::Deallocate(saved);
}
}   // namespace ns_NiTArray_SetSize_TESObjectCELL

// @f4 0x1429cc4b0
namespace ns_init_bAllowPluginPreCalcDataWipe {
// src: PC_PDB_2019 0x1429cc4b0: bAllowPluginPreCalcDataWipe. One definition, two functions: its dynamic initializer 0x1429cc4b0 and its atexit
// destructor 0x142b69360.
SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe("bAllowPluginPreCalcDataWipe:General", true);
}   // namespace ns_init_bAllowPluginPreCalcDataWipe

// @f4 0x1429cc510
namespace ns_init_bDefaultCOCPlacement {
// src: PC_PDB_2019 0x1429cc510: bDefaultCOCPlacement. One definition, two functions: its dynamic initializer 0x1429cc510 and its atexit
// destructor 0x142b693a0.
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);
}   // namespace ns_init_bDefaultCOCPlacement

// @f4 0x1429cc570
namespace ns_init_bUseCombinedObjects {
// src: PC_PDB_2019 0x1429cc570: bUseCombinedObjects. One definition, two functions: its dynamic initializer 0x1429cc570 and its atexit
// destructor 0x142b693e0.
SettingT<INISettingCollection> bUseCombinedObjects("bUseCombinedObjects:General", true);
}   // namespace ns_init_bUseCombinedObjects

// @f4 0x1429cc5d0
namespace ns_init_bUseMultibounds {
// src: PC_PDB_2019 0x1429cc5d0: bUseMultibounds. One definition, two functions: its dynamic initializer 0x1429cc5d0 and its atexit
// destructor 0x142b69420.
SettingT<INISettingCollection> bUseMultibounds("bUseMultibounds:General", true);
}   // namespace ns_init_bUseMultibounds

// @f4 0x1429cc650
namespace ns_init_fFlickeringLightDistance {
// src: PC_PDB_2019 0x1429cc650: fFlickeringLightDistance. One definition, two functions: its dynamic initializer 0x1429cc650 and its atexit
// destructor 0x142b69500.
SettingT<INISettingCollection> fFlickeringLightDistance("fFlickeringLightDistance:General", 1024.0f);
}   // namespace ns_init_fFlickeringLightDistance

// @f4 0x1429cc740
namespace ns_init_fSmallObjectSize {
// src: PC_PDB_2019 0x1429cc740: fSmallObjectSize. One definition, two functions: its dynamic initializer 0x1429cc740 and its atexit
// destructor 0x142b69540.
SettingT<INISettingCollection> fSmallObjectSize("fSmallObjectSize:General", 100.0f);
}   // namespace ns_init_fSmallObjectSize

// @f4 0x1429cc7b0
namespace ns_init_iMaxAnimatedRefDelayFrames {
// src: PC_PDB_2019 0x1429cc7b0: iMaxAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc7b0 and its atexit
// destructor 0x142b69580.
SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames("iMaxAnimatedRefDelayFrames:Animation", 1);
}   // namespace ns_init_iMaxAnimatedRefDelayFrames

// @f4 0x1429cc810
namespace ns_init_iMaxAnimatedRefPhysicsDelayFrames {
// src: PC_PDB_2019 0x1429cc810: iMaxAnimatedRefPhysicsDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc810 and its atexit
// destructor 0x142b695c0.
SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames("iMaxAnimatedRefPhysicsDelayFrames:Animation", 1);
}   // namespace ns_init_iMaxAnimatedRefPhysicsDelayFrames

// @f4 0x1429cc870
namespace ns_init_iMinAnimatedRefDelayFrames {
// src: PC_PDB_2019 0x1429cc870: iMinAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc870 and its atexit
// destructor 0x142b69600.
SettingT<INISettingCollection> iMinAnimatedRefDelayFrames("iMinAnimatedRefDelayFrames:Animation", 1);
}   // namespace ns_init_iMinAnimatedRefDelayFrames

// @f4 0x1429cc8d0
namespace ns_init_iNumCellWorldExtents {
// src: PC_PDB_2019 0x1429cc8d0: iNumCellWorldExtents. One definition, two functions: its dynamic initializer 0x1429cc8d0 and its atexit
// destructor 0x142b69640.
SettingT<INISettingCollection> iNumCellWorldExtents("iNumCellWorldExtents:Havok", 128);
}   // namespace ns_init_iNumCellWorldExtents

// @f4 0x1429cc9f0
namespace ns_init_uDefaultCombinedObjectLevelsXY {
// src: PC_PDB_2019 0x1429cc9f0: uDefaultCombinedObjectLevelsXY. One definition, two functions: its dynamic initializer 0x1429cc9f0 and its atexit
// destructor 0x142b69700.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
}   // namespace ns_init_uDefaultCombinedObjectLevelsXY

// @f4 0x1429cca50
namespace ns_init_uDefaultCombinedObjectLevelsZ {
// src: PC_PDB_2019 0x1429cca50: uDefaultCombinedObjectLevelsZ. One definition, two functions: its dynamic initializer 0x1429cca50 and its atexit
// destructor 0x142b69740.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);
}   // namespace ns_init_uDefaultCombinedObjectLevelsZ

// @f4 0x1429ccab0
namespace ns_init_uDistantObjectExtraHideDelayMS {
// src: PC_PDB_2019 0x1429ccab0: uDistantObjectExtraHideDelayMS. One definition, two functions: its dynamic initializer 0x1429ccab0 and its atexit
// destructor 0x142b69780.
SettingT<INISettingCollection> uDistantObjectExtraHideDelayMS("uDistantObjectExtraHideDelayMS:LOD", 0u);
}   // namespace ns_init_uDistantObjectExtraHideDelayMS

// @f4 0x142b69360
namespace ns_atexit_bAllowPluginPreCalcDataWipe {
// src: PC_PDB_2019 0x1429cc4b0: bAllowPluginPreCalcDataWipe. One definition, two functions: its dynamic initializer 0x1429cc4b0 and its atexit
// destructor 0x142b69360.
SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe("bAllowPluginPreCalcDataWipe:General", true);
}   // namespace ns_atexit_bAllowPluginPreCalcDataWipe

// @f4 0x142b693a0
namespace ns_atexit_bDefaultCOCPlacement {
// src: PC_PDB_2019 0x1429cc510: bDefaultCOCPlacement. One definition, two functions: its dynamic initializer 0x1429cc510 and its atexit
// destructor 0x142b693a0.
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);
}   // namespace ns_atexit_bDefaultCOCPlacement

// @f4 0x142b693e0
namespace ns_atexit_bUseCombinedObjects {
// src: PC_PDB_2019 0x1429cc570: bUseCombinedObjects. One definition, two functions: its dynamic initializer 0x1429cc570 and its atexit
// destructor 0x142b693e0.
SettingT<INISettingCollection> bUseCombinedObjects("bUseCombinedObjects:General", true);
}   // namespace ns_atexit_bUseCombinedObjects

// @f4 0x142b69420
namespace ns_atexit_bUseMultibounds {
// src: PC_PDB_2019 0x1429cc5d0: bUseMultibounds. One definition, two functions: its dynamic initializer 0x1429cc5d0 and its atexit
// destructor 0x142b69420.
SettingT<INISettingCollection> bUseMultibounds("bUseMultibounds:General", true);
}   // namespace ns_atexit_bUseMultibounds

// @f4 0x142b69500
namespace ns_atexit_fFlickeringLightDistance {
// src: PC_PDB_2019 0x1429cc650: fFlickeringLightDistance. One definition, two functions: its dynamic initializer 0x1429cc650 and its atexit
// destructor 0x142b69500.
SettingT<INISettingCollection> fFlickeringLightDistance("fFlickeringLightDistance:General", 1024.0f);
}   // namespace ns_atexit_fFlickeringLightDistance

// @f4 0x142b69540
namespace ns_atexit_fSmallObjectSize {
// src: PC_PDB_2019 0x1429cc740: fSmallObjectSize. One definition, two functions: its dynamic initializer 0x1429cc740 and its atexit
// destructor 0x142b69540.
SettingT<INISettingCollection> fSmallObjectSize("fSmallObjectSize:General", 100.0f);
}   // namespace ns_atexit_fSmallObjectSize

// @f4 0x142b69580
namespace ns_atexit_iMaxAnimatedRefDelayFrames {
// src: PC_PDB_2019 0x1429cc7b0: iMaxAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc7b0 and its atexit
// destructor 0x142b69580.
SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames("iMaxAnimatedRefDelayFrames:Animation", 1);
}   // namespace ns_atexit_iMaxAnimatedRefDelayFrames

// @f4 0x142b695c0
namespace ns_atexit_iMaxAnimatedRefPhysicsDelayFrames {
// src: PC_PDB_2019 0x1429cc810: iMaxAnimatedRefPhysicsDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc810 and its atexit
// destructor 0x142b695c0.
SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames("iMaxAnimatedRefPhysicsDelayFrames:Animation", 1);
}   // namespace ns_atexit_iMaxAnimatedRefPhysicsDelayFrames

// @f4 0x142b69600
namespace ns_atexit_iMinAnimatedRefDelayFrames {
// src: PC_PDB_2019 0x1429cc870: iMinAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc870 and its atexit
// destructor 0x142b69600.
SettingT<INISettingCollection> iMinAnimatedRefDelayFrames("iMinAnimatedRefDelayFrames:Animation", 1);
}   // namespace ns_atexit_iMinAnimatedRefDelayFrames

// @f4 0x142b69640
namespace ns_atexit_iNumCellWorldExtents {
// src: PC_PDB_2019 0x1429cc8d0: iNumCellWorldExtents. One definition, two functions: its dynamic initializer 0x1429cc8d0 and its atexit
// destructor 0x142b69640.
SettingT<INISettingCollection> iNumCellWorldExtents("iNumCellWorldExtents:Havok", 128);
}   // namespace ns_atexit_iNumCellWorldExtents

// @f4 0x142b696d0
namespace ns_atexit_sCellFactory {
// Destroys the global ConcreteFormFactory<TESObjectCELL, 63>: clears the factory slot of form type 63 (0x3f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectCELL;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectCELL (form type 63).
extern ConcreteFormFactory<TESObjectCELL, 63> sCellFactory;

// Destroys the global factory at shutdown.
void atexit_sCellFactory()
{
    sCellFactory.ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sCellFactory

// @f4 0x142b69700
namespace ns_atexit_uDefaultCombinedObjectLevelsXY {
// src: PC_PDB_2019 0x1429cc9f0: uDefaultCombinedObjectLevelsXY. One definition, two functions: its dynamic initializer 0x1429cc9f0 and its atexit
// destructor 0x142b69700.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
}   // namespace ns_atexit_uDefaultCombinedObjectLevelsXY

// @f4 0x142b69740
namespace ns_atexit_uDefaultCombinedObjectLevelsZ {
// src: PC_PDB_2019 0x1429cca50: uDefaultCombinedObjectLevelsZ. One definition, two functions: its dynamic initializer 0x1429cca50 and its atexit
// destructor 0x142b69740.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);
}   // namespace ns_atexit_uDefaultCombinedObjectLevelsZ

// @f4 0x142b69780
namespace ns_atexit_uDistantObjectExtraHideDelayMS {
// src: PC_PDB_2019 0x1429ccab0: uDistantObjectExtraHideDelayMS. One definition, two functions: its dynamic initializer 0x1429ccab0 and its atexit
// destructor 0x142b69780.
SettingT<INISettingCollection> uDistantObjectExtraHideDelayMS("uDistantObjectExtraHideDelayMS:LOD", 0u);
}   // namespace ns_atexit_uDistantObjectExtraHideDelayMS
