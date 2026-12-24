// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include <float.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x140fa9d90
namespace ns_Explosion_Manager_Add {
extern "C"
{
    extern __declspec(thread) int32_t etMemContextS_2;
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

class MemoryManagerAutoContext
{
public:
    explicit MemoryManagerAutoContext(int32_t aiContext)
        : m_iPrevious(etMemContextS_2)
    {
        etMemContextS_2 = aiContext;
    }

    ~MemoryManagerAutoContext()
    {
        etMemContextS_2 = m_iPrevious;
    }

private:
    int32_t m_iPrevious;
};

template <unsigned int BITS, unsigned int GEN>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return m_uiHandle == arOther.m_uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arOther) const { return m_uiHandle != arOther.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& arValue) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
        {
            if (static_cast<const T*>(data)[i] == arValue)
            {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void Add(const T& arValue)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            new (&static_cast<T*>(data)[uiIndex]) T(arValue);
        }
    }
};

template <typename T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <typename T, template <typename> class Op = BSTSingletonSDMOpStaticBuffer>
class BSTSingletonSDM
{
public:
    uint8_t m_pad;
};

class TESObjectREFR
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t uiRefCount;
    uint32_t pad2C;

    bool HasRefCount() const { return (uiRefCount & 0x3ff) != 0; }
};

class Explosion : public TESObjectREFR
{
public:
    class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void Add(Explosion* apExplosion);

        BSSpinLock ManagerLock;
        BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;
    };
};

// src: PC_PDB_2019 0x140fa9d90
void Explosion::Manager::Add(Explosion* apExplosion)
{
    MemoryManagerAutoContext context(0x5d);
    if (apExplosion)
    {
        BSAutoLock<BSSpinLock> lock(ManagerLock);
        if (apExplosion->HasRefCount())
        {
            BSPointerHandle<Explosion> hCreated = BSPointerHandleManagerInterface<Explosion, HandleManager>::CreateHandle(apExplosion);
            BSPointerHandle<Explosion> hHandle(hCreated);
            if (hHandle.m_uiHandle != BSUntypedPointerHandle_21_5_hNull)
            {
                if (listData.Find(hHandle) == 0xFFFFFFFF)
                {
                    listData.Add(hHandle);
                }
            }
        }
    }
}
}   // namespace ns_Explosion_Manager_Add

// @f4 0x140fa9ed0
namespace ns_Explosion_Manager_Remove {
extern __declspec(thread) unsigned etMemContextS_2;
extern const unsigned BSUntypedPointerHandle_21_5_hNull;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned next) : previous(etMemContextS_2) { etMemContextS_2 = next; }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }
private:
    unsigned previous;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : id(other.id) {}
    explicit BSPointerHandle(unsigned value) { id.value = value; }
    static BSPointerHandle FromPointer(T* object);
    bool operator==(const BSPointerHandle& other) const { return id.value == other.id.value; }
    Handle id;
};

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

class Explosion {
public:
    class Manager {
    public:
        void Remove(Explosion* apExplosion);
    private:
        void RemoveAtChecked(unsigned index);
        struct HandleList : BSTArrayHeapAllocator, BSTArrayBase {};
        char singleton;
        BSSpinLock ManagerLock;
        HandleList listData;
    };

    unsigned GetRefCount() const {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x28) & 0x3ff;
    }
};

template <class T, class Handle>
BSPointerHandle<T, Handle> BSPointerHandle<T, Handle>::FromPointer(T* object) {
    if (!object->GetRefCount())
        return BSPointerHandle(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
}

struct FindExplosion {
    Explosion* target;
    bool operator()(BSPointerHandle<Explosion> current) const {
        return BSPointerHandle<Explosion>::FromPointer(target) == current;
    }
};

// src: PC_PDB_2019 0x140fa9ed0
void Explosion::Manager::Remove(Explosion* apExplosion)
{
    ScopedMemoryContext context(0x5d);
    if (apExplosion) {
        BSAutoLock<BSSpinLock> guard(ManagerLock);
        const unsigned count = listData.size;
        unsigned found = ~0u;
        FindExplosion search = { apExplosion };
        for (unsigned i = 0; i < count && found == ~0u; ++i) {
            if (search(static_cast<const BSPointerHandle<Explosion>*>(listData.data)[i]))
                found = i;
        }
        if (found < listData.size)
            RemoveAtChecked(found);
    }
}
}   // namespace ns_Explosion_Manager_Remove

// @f4 0x140faa010
namespace ns_Explosion_Manager_RemoveAll {
extern __declspec(thread) uint32_t etMemContextS_2;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS_2) { etMemContextS_2 = a_context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

namespace Explosion {
class Manager {
public:
    void RemoveAll();

private:
    void RemoveAtChecked(uint32_t a_index);

public:
    uint32_t unk00;
    BSSpinLock lock;          // +0x04
    uint8_t unk0c[0x14];
    uint32_t count;           // +0x20
};
}

// Removes every explosion, first one each time, under the manager's lock, with the memory context set to 0x5d.
// src: PC_PDB_2019 0x140faa010
void Explosion::Manager::RemoveAll()
{
    MemoryContextScope context(0x5d);
    BSAutoLock<BSSpinLock> guard(lock);
    while (count) {
        RemoveAtChecked(0);
    }
}
}   // namespace ns_Explosion_Manager_RemoveAll

// @f4 0x140faa160
namespace ns_Explosion_Manager_Update_float {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(etMemContextS_2) {
    etMemContextS_2 = current;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
extern bool BSFadeNode_bFadeEnabled;
struct NiAVObject;
struct BSFadeNode;
struct NiAVMethods {
  void *base[6];
  BSFadeNode *(*asFadeNode)(NiAVObject *);
};
struct NiAVObject {
  NiAVMethods *methods;
  char objectState[0x100];
  struct Flags {
    unsigned __int64 value;
    bool Get(unsigned bit) const { return (value & (1ULL << bit)) != 0; }
  } m_uFlags;
  char fadeControl[0xc];
  unsigned char eMultType;
  bool testFlag(unsigned bit) const { return m_uFlags.Get(bit); }
};
struct BSFadeNode : NiAVObject {
  char fadeState[0x80];
  float fCurrentFade;
};
class TESObjectREFR;
struct RefMethods {
  void *base[136];
  void (*set3D)(TESObjectREFR *, void *, bool);
  void *sceneAccess[3];
  NiAVObject *(*get3D)(TESObjectREFR *);
  void *updateDispatch[58];
  void (*update)(TESObjectREFR *, float);
};
struct HandleObject {
  struct Methods {
    void *destructor;
    void (*deleteThis)(HandleObject *);
  } *methods;
  long count;
  void release() {
    if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
      methods->deleteThis(this);
  }
};
class TESObjectREFR {
public:
  RefMethods *methods;
  char formData[8];
  unsigned iFormFlags;
  char formInfo[12];
  HandleObject handle;
  char referenceData[0xda];
  unsigned char eModelState;
  bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};
class Explosion : public TESObjectREFR {
public:
  class Manager;
};
template <class T> struct NiPointer {
  T *ptr;
  explicit NiPointer(T *p) : ptr(p) {}

private:
  NiPointer(const NiPointer &);
  NiPointer &operator=(const NiPointer &);

public:
  ~NiPointer() {
    if (ptr)
      ptr->handle.release();
  }
};
template <class T> struct BSPointerHandle {
  unsigned id;
};
bool BSPointerHandleManagerInterface_Explosion_HandleManager_GetSmartPointer(BSPointerHandle<Explosion> &, Explosion *&);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR> &, TESObjectREFR *&);
bool TESObjectREFR_GetRefPersists(TESObjectREFR *);
BSPointerHandle<TESObjectREFR> *TESObjectREFR_GetHandle(TESObjectREFR *,
                                              BSPointerHandle<TESObjectREFR> *);
void DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(const BSPointerHandle<TESObjectREFR> &);

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
  void RemoveUnordered(unsigned index) {
    unsigned tail = size - index - 1;
    unsigned count = tail < 1u ? tail : 1u;
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
};
struct LockGuard {
  BSSpinLock *lock;
  LockGuard(BSSpinLock *l) : lock(l) { lock->Lock(); }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};
class Explosion::Manager {
public:
  struct TransientRefData {
    BSPointerHandle<TESObjectREFR> ref;
    float time;
  };
  unsigned singleton;
  BSSpinLock ManagerLock;
  BSTArray<BSPointerHandle<Explosion>> listData;
  BSTArray<TransientRefData> TransientRefA;
  void Update(float afSecondsElapsed);
};
// src: PC_PDB_2019 0x140faa160
void Explosion::Manager::Update(float afSecondsElapsed) {
  LockGuard guard(&ManagerLock);
  MemoryContext context(93);
  for (unsigned i = 0; i < listData.size; ++i) {
    Explosion *resolved = 0;
    BSPointerHandleManagerInterface_Explosion_HandleManager_GetSmartPointer(listData[i], resolved);
    NiPointer<Explosion> spref(resolved);
    if (spref.ptr) {
      if (!spref.ptr->IsDeleted())
        spref.ptr->methods->update(spref.ptr, afSecondsElapsed);
      if (spref.ptr->IsDeleted() && !TESObjectREFR_GetRefPersists(spref.ptr)) {
        BSPointerHandle<TESObjectREFR> handle;
        DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(*TESObjectREFR_GetHandle(spref.ptr, &handle));
        listData.RemoveUnordered(i--);
      }
    } else {
      listData.RemoveUnordered(i--);
    }
  }
  for (unsigned i = 0; i < TransientRefA.size; ++i) {
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(TransientRefA[i].ref, resolved);
    NiPointer<TESObjectREFR> spref(resolved);
    bool remove = true;
    if (spref.ptr) {
      NiAVObject *scene;
      BSFadeNode *root;
      if (spref.ptr->methods->get3D(spref.ptr) &&
          (scene = spref.ptr->methods->get3D(spref.ptr))->testFlag(14) &&
          (root = scene->methods->asFadeNode(scene))) {
        TransientRefData &record = TransientRefA[i];
        if (TransientRefA[i].time < 0.0f) {
          if (!root->testFlag(15) && BSFadeNode_bFadeEnabled &&
              root->fCurrentFade < 1.0f) {
            spref.ptr->methods->set3D(spref.ptr, 0, true);
            if (!TESObjectREFR_GetRefPersists(spref.ptr)) {
              BSPointerHandle<TESObjectREFR> handle;
              DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(*TESObjectREFR_GetHandle(spref.ptr, &handle));
            }
          } else
            remove = false;
        } else {
          record.time -= afSecondsElapsed;
          if (TransientRefA[i].time < 0)
            root->eMultType = 9;
          remove = false;
        }
      } else if (spref.ptr->eModelState == 1)
        remove = false;
    }
    if (remove)
      TransientRefA.RemoveUnordered(i--);
  }
}
}   // namespace ns_Explosion_Manager_Update_float

// @f4 0x140faa520
namespace ns_Explosion_Manager_SaveGame {
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

class TESForm
{
public:
	virtual ~TESForm();

	char pad08[0x20 - 0x8];
};

class BSHandleRefObject
{
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}

	long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T> class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	NiPointer& operator=(NiPointer&& arOther)
	{
		if (this != &arOther)
		{
			T* pOld = m_pObject;
			m_pObject = arOther.m_pObject;
			arOther.m_pObject = 0;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS> class BSUntypedPointerHandle
{
public:
	uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSSaveGameBuffer
{
public:
	virtual ~BGSSaveGameBuffer();

	void SaveVariableSizedValue(unsigned int auiValue);
	void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

	void SaveData(float afValue)
	{
		const unsigned int uiNewPosition = iBufferPosition + sizeof(float);
		if (uiNewPosition > iBufferSize)
			ExpandBuffer(uiNewPosition);
		*(float*)(pBuffer + iBufferPosition) = afValue;
		iBufferPosition = uiNewPosition;
	}

protected:
	void ExpandBuffer(unsigned int auiNewSize);

public:
	char* pBuffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;
};

class Explosion
{
public:
	class Manager
	{
	public:
		struct TransientRefData
		{
			BSPointerHandle<TESObjectREFR> hRef;
			float fTimer;
		};

		void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

		char pad00[0x4];
		BSSpinLock ManagerLock;
		BSTArray<BSPointerHandle<Explosion>, BSTArrayHeapAllocator> listData;
		BSTArray<TransientRefData, BSTArrayHeapAllocator> TransientRefA;
	};
};

// src: PC_PDB_2019 0x140faa520
void Explosion::Manager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
	BSTArray<TransientRefData, BSTArrayHeapAllocator>* pTransientRefs = &TransientRefA;
	const unsigned int uiCount = pTransientRefs ? TransientRefA.size : 0;
	apSaveGameBuffer->SaveVariableSizedValue(uiCount);
	for (unsigned int i = 0; i < uiCount; ++i)
	{
		TransientRefData& rData = (*pTransientRefs)[i];
		{
			NiPointer<TESObjectREFR> spRef;
			{
				NiPointer<TESObjectREFR> spTemp;
				BSPointerHandle<TESObjectREFR> hRef = rData.hRef;
				BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spTemp);
				spRef = static_cast<NiPointer<TESObjectREFR>&&>(spTemp);
			}
			apSaveGameBuffer->SaveFormID(spRef, 0);
		}
		apSaveGameBuffer->SaveData(rData.fTimer);
	}
}
}   // namespace ns_Explosion_Manager_SaveGame

// @f4 0x140faa6f0
namespace ns_Explosion_Manager_RemoveAtChecked {
// addr: 0x140faa6f0
// src: public symbol Explosion::Manager::RemoveAtChecked, PC_PDB_2019 0x140faa6f0

extern __declspec(thread) uint32_t etMemContextS_2;

static inline void MoveNoThrow(BSTArrayBase* a, void* items, uint32_t d, uint32_t s, uint32_t c, uint32_t sz) throw()
{
    a->MoveItems(items, d, s, c, sz);
}

struct HandleSlot {
    uint32_t bits;
};
void BSPointerHandleManagerInterface_Explosion_HandleManager_Destroy(HandleSlot* self) throw();

struct MemContext {
    uint32_t saved;
    MemContext(uint32_t v) throw() { saved = etMemContextS_2; etMemContextS_2 = v; }
    ~MemContext() throw() { etMemContextS_2 = saved; }
};

struct ExplosionManager {
    void Explosion_Manager_RemoveAtChecked(uint32_t auiIndex);

    char pad00[4];
    BSSpinLock lock;
    char pad0c[4];
    HandleSlot* data;
    uint32_t capacity;
    uint32_t pad1c;
    BSTArrayBase arr;
};

void ExplosionManager::Explosion_Manager_RemoveAtChecked(uint32_t auiIndex)
{
    MemContext ctx(0x5d);
    BSAutoLock<BSSpinLock> guard(lock);
    BSPointerHandleManagerInterface_Explosion_HandleManager_Destroy(&data[auiIndex]);
    uint32_t size = arr.size;
    uint32_t n = 1;
    uint32_t remaining = size - auiIndex - 1;
    if (remaining < n)
        n = remaining;
    MoveNoThrow(&arr, data, auiIndex, size - n, n, 4);
    --arr.size;
}
}   // namespace ns_Explosion_Manager_RemoveAtChecked

// @f4 0x140fab970
namespace ns_Explosion_SpawnExplosion {
class BGSExplosion;
class EffectItem;
class HandleManager;
class MagicCaster;
class MagicItem;
class NiLight;
class NonActorMagicCaster;
class TESObjectCELL;
class TESObjectWEAP;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct NiMatrix3 {
    __declspec(align(16)) float entry[3][4];
};

class BGSExplosion : public TESForm {
public:
    unsigned char pad_0020[0x114];
    unsigned int uiFlags;
};

struct SpawnExplosionData {
    BGSExplosion* pExplosionBase;
    TESObjectCELL* pCell;
    TESObjectREFR* pOwnerRef;
    TESObjectREFR* pExplodedRef;
    TESObjectREFR* pSpawnRef;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicCaster* pCaster;
    NiPoint3 Origin;
    NiMatrix3 Rotation;
    float fScale;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = NULL) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOldObject = m_pObject;
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPtr) {
        return *this = arPtr.m_pObject;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static ObjectRefHandle CreateHandle(T* apObject);
    static __declspec(noalias) bool GetSmartPointer(const ObjectRefHandle& arHandle, NiPointer<T>& arSmartPointer); // Q14: avoids spurious local alias escape
};

class ActorCause {
public:
    ActorCause(Actor* apActor);

    uint32_t uiData[6];
};

class Projectile : public TESObjectREFR {
public:
    ObjectRefHandle GetShooter() const { return hShooter; }

    unsigned char pad_0110[0x98];
    ObjectRefHandle hShooter;
};

struct hknpClosestUniqueBodyIdHitCollector {
    unsigned char data[1040];
};

struct BSSoundHandle {
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint32_t uiState;
};

template <class T>
class BGSObjectInstanceT {
public:
    TESForm* pForm;
    void* pInstanceData;
};

class Explosion : public TESObjectREFR {
public:
    class Manager {
    public:
        void Add(Explosion* apExplosion);
    };
    class ExplosionTarget;

    static Explosion* SpawnExplosion(SpawnExplosionData& arData);
    ObjectRefHandle GetOwner() const { return hOwner; }

    hknpClosestUniqueBodyIdHitCollector Collector;
    void* hExplosionDBHandle;
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fDamageMult;
    BSSimpleList<ExplosionTarget*> TargetList;
    BSTArrayBase SoundHandleA_base;
    unsigned char SoundHandleA_buf[0x28];
    NiPointer<NiLight> spLight;
    ObjectRefHandle hOwner;
    ObjectRefHandle hExplodedRef;
    ObjectRefHandle hCreatedRef;
    ActorCause* spActorCause;
    NonActorMagicCaster* pCaster;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    int iFrameCount;
    NiPoint3A ClosestPoint;
    NiPoint3A ClosestPointNormal;
    float fCalculatedDamage;
    float fScale;
    unsigned int uiFlags;
};

class IExplosionFactory {
public:
    virtual ~IExplosionFactory();
    virtual Explosion* Create(SpawnExplosionData& arData) = 0;
};

extern __declspec(thread) unsigned int etMemContextS_2;
extern bool bExplosionFactoriesInitialized_Explosion;
extern IExplosionFactory* pExplosionFactoriesA_Explosion[2];
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern Explosion::Manager* BSTSingletonSDMBase_pinstanceS_262;

bool TESObjectREFR_CanBeMoved(TESObjectREFR* apRef);

struct AutoMemContext {
    unsigned int uiOldContext;
    AutoMemContext(unsigned int auiContext) {
        uiOldContext = etMemContextS_2;
        etMemContextS_2 = auiContext;
    }
    ~AutoMemContext() {
        etMemContextS_2 = uiOldContext;
    }
};

static inline IExplosionFactory* GetExplosionFactory(unsigned char aucType) {
    if (!bExplosionFactoriesInitialized_Explosion) {
        bExplosionFactoriesInitialized_Explosion = true;
        memset(pExplosionFactoriesA_Explosion, 0, sizeof(pExplosionFactoriesA_Explosion));
    }
    return (aucType < 2) ? pExplosionFactoriesA_Explosion[aucType] : NULL;
}

static inline ObjectRefHandle GetRefHandle(TESObjectREFR* apRef) {
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

static inline ActorCause* CreateActorCause(Actor* apActor) {
    void* pMem = MemoryManager::Instance().Allocate(sizeof(ActorCause), 0, false);
    if (pMem)
        return new (pMem) ActorCause(apActor);
    return NULL;
}

// src: PC_PDB_2019 0x140fab970
Explosion* Explosion::SpawnExplosion(SpawnExplosionData& arData) {
    AutoMemContext memContext(0x5d);
    Explosion* pExplosion = NULL;
    if (arData.pExplosionBase && arData.pCell) {
        {
            TESObjectREFR* pOwner = arData.pOwnerRef;
            NiPointer<TESObjectREFR> spshooter(pOwner);
            if (pOwner) {
                typedef Projectile* (__fastcall* IsProjectileFn)(TESObjectREFR*);
                Projectile* pProj = (*reinterpret_cast<IsProjectileFn* const*>(pOwner))[182](pOwner);
                if (pProj) {
                    NiPointer<TESObjectREFR> spTemp;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pProj->GetShooter(), spTemp);
                    if (spTemp)
                        spshooter = spTemp;
                }
            }

            unsigned int uiType = (arData.pExplosionBase->uiFlags >> 7) & 1;
            IExplosionFactory* pFactory = GetExplosionFactory(static_cast<unsigned char>(uiType));
            if (pFactory)
                pExplosion = pFactory->Create(arData);

            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(pExplosion);
        }

        if (pExplosion) {
            NiPointer<TESObjectREFR> spowner;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pExplosion->GetOwner(), spowner);
            if (spowner) {
                Actor* pActor = (spowner->cFormType == 0x41) ? static_cast<Actor*>(spowner.m_pObject) : NULL;
                ActorCause* pActorCause = NULL;
                if (pActor) {
                    pActorCause = CreateActorCause(pActor);
                } else {
                    typedef ActorCause* (__fastcall* GetActorCauseFn)(TESObjectREFR*);
                    pActorCause = (*reinterpret_cast<GetActorCauseFn* const*>(spowner.m_pObject))[102](spowner);
                }
                typedef void (__fastcall* SetActorCauseFn)(Explosion*, ActorCause*);
                (*reinterpret_cast<SetActorCauseFn* const*>(pExplosion))[101](pExplosion, pActorCause);
            }

            pExplosion->hExplodedRef = GetRefHandle(arData.pExplodedRef);

            if (arData.pExplodedRef && TESObjectREFR_CanBeMoved(arData.pExplodedRef))
                arData.pExplodedRef->AddChange(4);

            typedef void (__fastcall* InitializeFn)(Explosion*);
            (*reinterpret_cast<InitializeFn* const*>(pExplosion))[198](pExplosion);
            BSTSingletonSDMBase_pinstanceS_262->Add(pExplosion);
        }
    }

    return pExplosion;
}
}   // namespace ns_Explosion_SpawnExplosion

// @f4 0x140fabc60
namespace ns_Explosion_Initialize {
extern __declspec(thread) uint32_t etMemContextS_2;
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
    uint32_t saved;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    void operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
};
class MemoryManager {
  public:
    void Deallocate(void *, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList *);
class ExtraDataList {
  public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            ExtraDataList_dtor(this);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(this, false);
        }
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
  public:
    unsigned value;
};
template <class T, class Storage> class BSPointerHandle : public Storage {
  public:
    BSPointerHandle() {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESBoundObject;
class TESDataHandler;
class TESForm;
class TESLeveledList;
class Actor;
struct TESWorldSpace;
struct TESObjectCELL;
struct RefCount {
    virtual void destroy();
    virtual void DeleteThis();
    long count;
    void release() {
        long remaining = _InterlockedDecrement(&count);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
struct ActorCause;
struct ReferenceMethods {
    void *pad[101];
    void (*SetActorCause)(TESObjectREFR *, ActorCause *);
};

class BSScrapArrayAllocator;
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
class BSScrapArrayAllocator {
  public:
    void *heap;
    void *data;
    unsigned capacity;
    void Deallocate() { BSScrapArrayAllocator_Deallocate(this); }
};
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &arFunctor,
                          unsigned auiReserveSize, unsigned auiElemSize);
extern void ContainerItemExtra_dtor(void *self);

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray() {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    BSScrapArray(unsigned reserve, unsigned elemSize) {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, elemSize);
    }
    __forceinline void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        T *next = static_cast<T *>(data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i, ++next)
            next->~T();
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

struct INSTANCE_FILTER {
    unsigned a;
    unsigned short b;
    unsigned char c;
    BSScrapArray<char> array;
    INSTANCE_FILTER() : a(0), b(0), c(0) {}
};
extern const INSTANCE_FILTER &INSTANCE_FILTER_operator_assign(INSTANCE_FILTER *self, const INSTANCE_FILTER &arSource);

struct ContainerItemExtra {
    char data[0x18];
    ~ContainerItemExtra() { ContainerItemExtra_dtor(this); }
};
struct CALCED_OBJECT {
    TESForm *pForm;
    char pad08[0x10];
    ContainerItemExtra extra;
    INSTANCE_FILTER filter;
};

struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR *) {}
    NiPoint3 location, direction;
    TESBoundObject *object;
    TESObjectCELL *interior;
    TESWorldSpace *world;
    TESObjectREFR *reference;
    void *addPrimitive;
    void *additionalData;
    struct ExtraOwner {
        ExtraDataList *ptr;
        ~ExtraOwner() {
            if (ptr)
                ptr->release();
        }
    } extra;
    INSTANCE_FILTER *instanceFilter;
    void *modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;
};

class TESDataHandler {
  public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA &);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void *, void *);
extern TESLeveledList *TESLeveledList_GetFormAsLeveledList(TESForm *apForm);
extern unsigned short Actor_GetLevel(Actor const *self);
extern void TESLeveledList_CalculateCurrentFormList(TESLeveledList *self, unsigned short asLevel, unsigned short asCount, void *arOutCont,
                          int aeAllBelowForce, bool abClampToPlayer, INSTANCE_FILTER *apInstanceFilter,
                          char const *apOverrideName);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern void TESObjectREFR_SetWantsDelete(TESObjectREFR *self, bool abVal);
extern bool TES_IsCellLoaded(void *self, TESObjectCELL *apCell, bool abIgnorebuffered);
extern void Explosion_Manager_AddTransientRef(void *self, TESObjectREFR &arRef, float afDelay);
extern int BSModelDB_Request(char const *apNameText, void *arResult, void *arArgs, unsigned int auiPriority);
extern Actor *pPlayer_2;
extern void *tes_2;
extern void *BSTSingletonSDMBase_pinstanceS_262;

struct ArgsType {
    int lod;
    unsigned loadLevel;
    unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1, createFadeNode : 1,
        loadTextures : 1;
    ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false,
             bool aErrorMarker = true, bool aProcess = true, bool aFade = false, bool aTextures = true)
        : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen),
          useErrorMarker(aErrorMarker), performProcess(aProcess), createFadeNode(aFade), loadTextures(aTextures) {}
};

struct TESModel {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual const char *GetModel();
    char pad08[0x78];
};
struct BGSExplosion {
    char pad00[0x78];
    TESModel model;
    TESForm *pPlacedObject;
    char pad100[0x134 - 0x100];
    unsigned flags;
    char pad138[4];
    float fAudioLifetime;
    bool Test(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct ModelDBState {
    char pad[0x360];
    unsigned flags;
    bool Test(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
extern ModelDBState *pSaveLoadGame_2;

class TESObjectREFR {
  public:
    ReferenceMethods *methods;
    char pad08[8];
    unsigned flags;
    char pad14[0xc];
    RefCount references;
    char pad30[0x88];
    TESObjectCELL *pParentCell;
    NiPoint3 angle;
    float angleW;
    NiPoint3 location;
    char pad_dc[4];
    BGSExplosion *pData;
};

class Explosion : public TESObjectREFR {
  public:
    char pad_e8[0x520 - 0xe8];
    char hExplosionDBHandle[8];
    char pad528[0x598 - 0x528];
    ObjectRefHandle hCreatedRef;
    char pad59c[4];
    ActorCause *spActorCause;
    void Initialize();
};

// src: PC_PDB_2019 0x140fabc60
void Explosion::Initialize() {
    ScopedMemoryContext scope(0x5d);
    ArgsType args;
    BSModelDB_Request(pData->model.GetModel(), &hExplosionDBHandle, &args, 0);
    if (pSaveLoadGame_2->Test(1))
        return;
    TESForm *pObject = pData->pPlacedObject;
    if (!pObject)
        return;
    TESLeveledList *list = TESLeveledList_GetFormAsLeveledList(pObject);
    INSTANCE_FILTER filter;
    if (list) {
        BSScrapArray<CALCED_OBJECT> calcobjA(0x10, 0x58);
        TESLeveledList_CalculateCurrentFormList(list, Actor_GetLevel(pPlayer_2), 1, &calcobjA, 0, true, &filter, 0);
        TESForm *pCalced;
        if (calcobjA.size && (pCalced = calcobjA[0].pForm))
            INSTANCE_FILTER_operator_assign(&filter, calcobjA[0].filter);
        else
            pCalced = 0;
        pObject = pCalced;
    }
    if (pObject) {
        TESObjectCELL *cell = pParentCell;
        TESWorldSpace *world = TESObjectREFR_GetWorldSpace(this);
        NEW_REFR_DATA data;
        data.location = location;
        data.direction = angle;
        data.object = reinterpret_cast<TESBoundObject *>(pObject);
        data.interior = cell;
        data.world = world;
        data.reference = 0;
        data.addPrimitive = 0;
        data.additionalData = 0;
        data.extra.ptr = 0;
        data.instanceFilter = &filter;
        data.modExtra = 0;
        data.maxLevel = 0;
        data.forcePersist = false;
        data.clearStillLoadingFlag = true;
        data.initializeScripts = true;
        data.initiallyDisabled = false;
        hCreatedRef = BSTSingletonSDMBase_pinstanceS_17->CreateReferenceAtLocation(data);
        TESObjectREFR *retained = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hCreatedRef, &retained);
        struct { TESObjectREFR *p; } h = { retained };
        if (h.p) {
            h.p->flags |= 0x8000000;
            if (spActorCause)
                h.p->methods->SetActorCause(h.p, spActorCause);
            if (!pData->Test(9)) {
                TESObjectREFR_SetWantsDelete(h.p, true);
                if (TES_IsCellLoaded(tes_2, h.p->pParentCell, false) && pData->fAudioLifetime > 0.0f)
                    Explosion_Manager_AddTransientRef(BSTSingletonSDMBase_pinstanceS_262, *h.p, pData->fAudioLifetime);
            }
            h.p->references.release();
        }
    }
}
}   // namespace ns_Explosion_Initialize

// @f4 0x140faca20
namespace ns_Explosion_LoadGame {
extern __declspec(thread) uint32_t etMemContextS_2;

class BGSLoadGameBuffer;

void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* dest, uint32_t size, uint32_t elementSize);
void BGSLoadGameBuffer_LoadData_NiPoint3A_u_int(BGSLoadGameBuffer* buffer, void* dest, uint32_t size);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer* buffer, uint32_t* formID);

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

struct Shared
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    long refCount;
};

Shared* ActorCause_GetActorCauseByID(uint32_t id);
void ActorCause_DecRefCount(Shared* object);

struct SharedPtr
{
    Shared* ptr;

    SharedPtr& operator=(Shared* object)
    {
        Shared* old = ptr;
        if (object != old) {
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            ptr = object;
            if (old) {
                ActorCause_DecRefCount(old);
            }
        }
        return *this;
    }
};

class TESObjectREFR;

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;  // 08
    uint16_t unk10;     // 10
    uint8_t type;       // 12
    uint8_t unk13;      // 13
    uint32_t unk14;     // 14
};

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class ExtraMagicCaster : public BSExtraData, public MagicCaster
{
public:
    ExtraMagicCaster();
    virtual ~ExtraMagicCaster();
};

struct ObjectRefHandle
{
    ObjectRefHandle() : handle(0) {}
    uint32_t handle;
};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    NonActorMagicCaster(TESObjectREFR* ref) : refr(ref) {}

    void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    void operator delete(void* object) { GetMemoryManager().Deallocate(object, false); }
    virtual ~NonActorMagicCaster();

    TESObjectREFR* refr;  // 60
    ObjectRefHandle blameActor;  // 68
};

struct Data
{
    uint64_t unk00;
    uint64_t unk08;

    void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(BGSLoadGameBuffer* buffer);
};

struct ContextScope
{
    ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

struct Vector
{
    float x;
    float y;
    float z;
    float w;
};

struct Ref
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint32_t unk528;
    uint32_t unk52C;
    uint32_t unk530;
    uint32_t unk534;
    uint32_t unk538;
    uint32_t unk53C;
    uint32_t unk540;
    uint32_t unk544;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint32_t unk590;
    uint32_t unk594;
    uint32_t unk598;
    uint32_t unk59C;
    SharedPtr unk5A0;
    NonActorMagicCaster* magicCaster;
    Data unk5B0;
    int32_t unk5C0;
    uint32_t unk5C4;
    uint64_t unk5C8;
    Vector unk5D0;
    Vector unk5E0;
    uint32_t unk5F0;
    uint32_t unk5F4;
    uint32_t flags;
};

void TESObjectREFR_LoadGame(Ref* self, BGSLoadGameBuffer* buffer);

void Explosion_LoadGame(Ref* self, BGSLoadGameBuffer* buffer)
{
    ContextScope context(0x5d);
    TESObjectREFR_LoadGame(self, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk528, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk52C, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk538, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk53C, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk540, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->flags, 4, 4);
    self->flags &= ~0x40u;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk5C0, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk534, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk544, 4, 4);
    BGSLoadGameBuffer_LoadData_NiPoint3A_u_int(buffer, &self->unk5D0, 0x10);
    BGSLoadGameBuffer_LoadData_NiPoint3A_u_int(buffer, &self->unk5E0, 0x10);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk5F0, 4, 4);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(buffer, &self->unk590);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(buffer, &self->unk594);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(buffer, &self->unk598);
    self->unk5B0.BGSObjectInstance_LoadGame_BGSLoadFormBuffer(buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &self->unk5F4, 4, 4);

    uint32_t id = 0xFFFFFFFF;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &id, 4, 4);
    self->unk5A0 = ActorCause_GetActorCauseByID(id);

    bool hasCaster = true;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &hasCaster, 1, 1);
    if (hasCaster) {
        if (!self->magicCaster) {
            self->magicCaster = new NonActorMagicCaster((TESObjectREFR*)self);
        }
        self->magicCaster->LoadGame(buffer);
    }

    if (self->unk5C0 > 0) {
        self->flags |= 0xE;
    }
}
}   // namespace ns_Explosion_LoadGame

// @f4 0x140facf90
namespace ns_Explosion_GetDamage {
class ActorValueInfo {
public:
    uint8_t pad000[0x170];
    int32_t eType;   // +0x170
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
};

class ActorBase {
public:
    virtual ~ActorBase();
    uint8_t pad008[0x50];
};

class Actor : public ActorBase, public ActorValueOwner {
};

class CombatFormulas {
public:
    static float GetDamageSkillMultiplier(const ActorValueOwner* owner, float skill);
};

// Instance data of a form; reference counted.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // +0x08
};

class WeaponInstanceData : public TBO_InstanceData {
public:
    uint8_t pad010[0x110];
    ActorValueInfo* pSkill;   // +0x120
};

class TESForm;

class TESObjectWEAP {
public:
    uint8_t pad000[0x198];
    WeaponInstanceData WeaponData;   // +0x198
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pOld = pInstanceData;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    TESForm* pObject;                  // +0x00
    TBO_InstanceData* pInstanceData;   // +0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstance& other) : BGSObjectInstance(other) {}
    const ActorValueInfo* GetSkill() const
    {
        return pInstanceData ? ((const WeaponInstanceData*)pInstanceData)->pSkill : ((T*)pObject)->WeaponData.pSkill;
    }
};

class BGSExplosion {
public:
    uint8_t pad000[0x120];
    float fDamage;   // +0x120
};

class Explosion {
public:
    float GetDamage();
    Actor* GetOwnerActor() const;

    uint8_t pad000[0xE0];
    BGSExplosion* pExplosion;         // +0x0E0
    uint8_t pad0E8[0x45C];
    float fDamageMult;                // +0x544
    uint8_t pad548[0x68];
    BGSObjectInstance WeaponSource;   // +0x5B0
    uint8_t pad5C0[0x30];
    float fDamage;                    // +0x5F0
};

float Explosion::GetDamage()
{
    if (fDamage >= 0.0f)
        return fDamage;
    {
        float damage = 0.0f;
        if (pExplosion)
            damage = pExplosion->fDamage;
        fDamage = damage * fDamageMult;
        TESForm* pWeapon;
        {
            BGSObjectInstance source(WeaponSource);
            pWeapon = source.pObject;
        }
        if (pWeapon) {
            Actor* pOwner = GetOwnerActor();
            if (pOwner) {
                BGSObjectInstanceT<TESObjectWEAP> weapon(WeaponSource);
                const ActorValueInfo* pSkill = weapon.GetSkill();
                if (pSkill && pSkill->eType == 2) {
                    fDamage *= CombatFormulas::GetDamageSkillMultiplier(pOwner, pOwner->GetActorValue(*pSkill));
                }
            }
        }
    }
    return fDamage;
}
}   // namespace ns_Explosion_GetDamage

// @f4 0x140fad140
namespace ns_Explosion_SetActorCause {
class ActorCause {
public:
    void IncRefCount() {
        _InterlockedIncrement(&iRefCount);
    }
    void DecRefCount();

    uint32_t hActor;
    NiPoint3 kOrigin;
    int32_t iActorCauseID;
    volatile long iRefCount;
};

template <class T>
struct BSTSmartPointerGamebryoRefCount {
    static void Increment(T* apPtr) {
        apPtr->IncRefCount();
    }
    static void Decrement(T* apPtr) {
        apPtr->DecRefCount();
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer() {
        if (pPtr)
            RefCountPolicy<T>::Decrement(pPtr);
    }

    BSTSmartPointer& operator=(T* apPtr) {
        if (pPtr != apPtr) {
            if (pPtr)
                RefCountPolicy<T>::Decrement(pPtr);
            if (apPtr)
                RefCountPolicy<T>::Increment(apPtr);
            pPtr = apPtr;
        }
        return *this;
    }

    T* pPtr;
};

struct ClosestUniqueBodyIdHitCollectorData {
    uint64_t entries[130];
};

struct SoundHandleArrayData {
    uint64_t entries[6];
};

class Explosion : public TESObjectREFR {
public:
    virtual void SetActorCause(ActorCause* apActorCause);

    ClosestUniqueBodyIdHitCollectorData Collector;
    void* hExplosionDBHandle;
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fDamageMult;
    void* targetListItem;
    void* targetListNext;
    SoundHandleArrayData SoundHandleA;
    void* spLight;
    uint32_t hOwner;
    uint32_t hExplodedRef;
    uint32_t hCreatedRef;
    BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> spActorCause;
};

static inline void AcquireRef(ActorCause* apCause)
{
    if (apCause)
        apCause->IncRefCount();
}

static inline void ReleaseRef(ActorCause* apCause)
{
    if (apCause)
        apCause->DecRefCount();
}

static inline void CompareAndSwap(
    BSTSmartPointer<ActorCause>& arDest,
    ActorCause* apExchange,
    BSTSmartPointer<ActorCause>& arResult)
{
    AcquireRef(apExchange);
    ActorCause* pOld = arDest.pPtr;
    AcquireRef(pOld);
    arResult = static_cast<ActorCause*>(
        _InterlockedCompareExchangePointer(reinterpret_cast<void**>(&arDest.pPtr), apExchange, pOld));
    if (arResult.pPtr == pOld && pOld != apExchange) {
        AcquireRef(apExchange);
        ReleaseRef(pOld);
    }
    ReleaseRef(pOld);
    ReleaseRef(apExchange);
}

// src: PC_PDB_2019 0x140fad140
void Explosion::SetActorCause(ActorCause* apActorCause)
{
    BSTSmartPointer<ActorCause> spResult;
    AcquireRef(apActorCause);
    CompareAndSwap(spActorCause, apActorCause, spResult);
    ReleaseRef(apActorCause);
}
}   // namespace ns_Explosion_SetActorCause

// @f4 0x140fad790
namespace ns_Explosion_AddTarget {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray();
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(void* apBase);

template <class T, class Allocator>
BSTArray<T, Allocator>::BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&this->size);
}

// The game's main heap (only what this unit uses).
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);

    uint8_t aUnknown[0x480];
};

// The current thread's memory context, set for the lifetime of the object.
extern __declspec(thread) uint32_t etMemContextS_2;

class ScopedMemoryContext {
public:
    ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() { kHandle.uiHandle = 0; }

    Handle kHandle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class TESObjectREFR {
public:
    uint32_t QRefCount() const { return uiRefCount & 0x3ff; }

    uint8_t aUnknown[0x28];
    uint32_t uiRefCount;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class Explosion {
public:
    // One reference the explosion hits.
    class ExplosionTarget {
    public:
        ExplosionTarget() : uiFlags(0), fDistance(FLT_MAX) {}

        void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        void operator delete(void* apMemory);

        bool GetFlag1() const { return (uiFlags & 1) != 0; }
        bool GetFlag2() const { return ((uiFlags >> 1) & 1) != 0; }
        void SetFlag1(bool abValue) {
            if (abValue) {
                uiFlags |= 1;
            } else {
                uiFlags &= ~1;
            }
        }
        void SetFlag2(bool abValue) {
            if (abValue) {
                uiFlags |= 2;
            } else {
                uiFlags &= ~2;
            }
        }

        BSPointerHandle<TESObjectREFR> hRef;
        uint32_t uiFlags;
        float fDistance;
        BSTArray<void*> kLimbs;
    };

    ExplosionTarget* AddTarget(TESObjectREFR* apRef, bool abFlag1, bool abFlag2, float afDistance);

    uint8_t aUnknown[0x548];
    BSSimpleList<ExplosionTarget*> kTargets;
};

// A list node holding one target, with no successor yet.
struct ExplosionTargetNode : public BSSimpleList<Explosion::ExplosionTarget*> {
    ExplosionTargetNode(Explosion::ExplosionTarget* apItem) {
        m_item = apItem;
        m_pkNext = nullptr;
    }

    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);
};

inline BSSimpleList<Explosion::ExplosionTarget*>* InitNode(void* apMemory, Explosion::ExplosionTarget* apItem) {
    BSSimpleList<Explosion::ExplosionTarget*>* pNode = static_cast<BSSimpleList<Explosion::ExplosionTarget*>*>(apMemory);
    pNode->m_item = apItem;
    pNode->m_pkNext = nullptr;
    return pNode;
}

// Returns the target entry for the reference, adding one when the explosion has none yet.
// src: PC_PDB_2019 0x140fad790
Explosion::ExplosionTarget* Explosion::AddTarget(TESObjectREFR* apRef, bool abFlag1, bool abFlag2, float afDistance) {
    ScopedMemoryContext kContext(0x5d);
    BSSimpleList<ExplosionTarget*>* pList = &kTargets;
    BSSimpleList<ExplosionTarget*>* pNode = pList;
    BSPointerHandle<TESObjectREFR> hRef;
    if (apRef && apRef->QRefCount() == 0) {
        hRef.kHandle.uiHandle = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandle<TESObjectREFR> hNew = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
        hRef = hNew;
    }
    for (; pNode; pNode = pNode->m_pkNext) {
        if (!pNode->m_pkNext && !pNode->m_item) {
            break;
        }
        ExplosionTarget* pTarget = pNode->m_item;
        if (pTarget && pTarget->hRef.kHandle.uiHandle == hRef.kHandle.uiHandle) {
            if (abFlag1 && !pTarget->GetFlag1()) {
                pTarget->SetFlag1(true);
            }
            if (abFlag2 && !pTarget->GetFlag2()) {
                pTarget->SetFlag2(true);
            }
            if (!(afDistance >= pTarget->fDistance)) {
                pTarget->fDistance = afDistance;
            }
            return pTarget;
        }
    }
    ExplosionTarget* pTarget = new ExplosionTarget;
    pTarget->hRef = hRef;
    pTarget->SetFlag1(abFlag1);
    pTarget->SetFlag2(abFlag2);
    pTarget->fDistance = afDistance;
    if (pList->m_item) {
        BSSimpleList<ExplosionTarget*>* pNewNode = new ExplosionTargetNode(pList->m_item);
        pNewNode->m_pkNext = pList->m_pkNext;
        pList->m_pkNext = pNewNode;
        pList->m_item = pTarget;
    } else {
        pList->m_item = pTarget;
    }
    return pTarget;
}
}   // namespace ns_Explosion_AddTarget

// @f4 0x140fae220
#pragma push_macro("VSLOT")
namespace ns_Explosion_ApplyForces {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject;

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

// stand-in for hknpCollisionResult (0x60 bytes)
struct hknpCollisionResult
{
    uint8_t m_pad00[0x40];
    hknpBodyId m_hitBodyId;               // 40
    uint8_t m_pad44[0x4c - 0x44];
    uint32_t m_hitCollisionFilterInfo;    // 4C
    uint8_t m_pad50[0x60 - 0x50];
};

class hknpCollisionQueryCollector
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual bool hasHit() const;                          // +0x20
    virtual int getNumHits() const;                       // +0x28
    virtual const hknpCollisionResult* getHits() const;   // +0x30
};

class hknpClosestUniqueBodyIdHitCollector : public hknpCollisionQueryCollector
{
public:
    uint8_t m_pad08[0x420 - 0x8];
};

class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    bool IsBodyStaticOrKeyframed() const;

    NiAVObject* GetSceneObject() const { return m_pSceneObject; }

    uint8_t pad00[0x10];
    NiAVObject* m_pSceneObject;   // 10
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator!=(BSPointerHandle arRhs) const { return kHandle.iHandle != arRhs.kHandle.iHandle; }

    Handle kHandle;
};

class TESBoundObject : public TESForm
{
};

// stand-in for BGSExplosion
class BGSExplosion : public TESBoundObject
{
public:
    uint8_t pad020[0x134 - 0x20];
    unsigned int uiFlags;   // 134 (BGSExplosionData)
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;          // B8
    uint8_t pad0c0[0xe0 - 0xc0];
    TESBoundObject* pObjectReference;    // E0
    uint8_t pad0e8[0x110 - 0xe8];
};

enum ACTOR_CRITICAL_STAGE
{
    CS_NONE = 0,
    CS_GOO_START = 1
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pad110[0x378 - 0x110];
    ACTOR_CRITICAL_STAGE eCriticalStage;   // 378
};

class Explosion : public TESObjectREFR
{
public:
    void ApplyForces();

protected:
    void PushBody(bhkNPCollisionObject* apCollisionObject);

public:
    hknpClosestUniqueBodyIdHitCollector Collector;          // 110
    uint8_t pad530[0x594 - 0x530];
    BSPointerHandle<TESObjectREFR> hExplodedRef;            // 594
    uint8_t pad598[0x5f8 - 0x598];
    unsigned int uiFlags;                                   // 5F8
};

// src: PC_PDB_2019 0x140fae220
void Explosion::ApplyForces()
{
    bool bPushSourceRefOnly = (static_cast<BGSExplosion*>(pObjectReference)->uiFlags >> 5) & 1;
    hknpBSWorld* pWorld = pParentCell->GetHavokWorld()->pWorld;
    if (Collector.hasHit())
    {
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        for (int i = 0; i < Collector.getNumHits(); ++i)
        {
            const hknpCollisionResult& kHit = Collector.getHits()[i];
            hknpBodyId kBodyId = kHit.m_hitBodyId;
            bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(pWorld, kBodyId);
            unsigned int uiLayer = kHit.m_hitCollisionFilterInfo & 0x7f;
            if (bPushSourceRefOnly || uiLayer == 0x20)
            {
                NiPointer<TESObjectREFR> spRef(TESObjectREFR::FindReferenceFor3D(pCollisionObject ? pCollisionObject->GetSceneObject() : 0));
                if (bPushSourceRefOnly && (!spRef || spRef->GetHandle() != hExplodedRef))
                    continue;
                if (spRef)
                {
                    TESForm* pActorForm = spRef->cFormType == 0x41 ? spRef.m_pObject : 0;
                    Actor* pActor = pActorForm ? static_cast<Actor*>(spRef.m_pObject) : 0;
                    if (pActor && pActor->eCriticalStage == CS_GOO_START)
                        continue;
                }
            }
            if (pCollisionObject && (!pCollisionObject->IsBodyStaticOrKeyframed() || uiLayer == 0x14) && uiLayer != 0x1e)
                PushBody(pCollisionObject);
        }
    }
    uiFlags |= 8;
}
}   // namespace ns_Explosion_ApplyForces
#pragma pop_macro("VSLOT")

// @f4 0x142ab4f00
namespace ns_init_iExplosionDebug {
// src: PC_PDB_2019 0x142ab4f00: iExplosionDebug. One definition, two functions: its dynamic initializer 0x142ab4f00 and its atexit
// destructor 0x142be86a0.
SettingT<GameSettingCollection> iExplosionDebug("iExplosionDebug", 0);
}   // namespace ns_init_iExplosionDebug

// @f4 0x142be86a0
namespace ns_atexit_iExplosionDebug {
// src: PC_PDB_2019 0x142ab4f00: iExplosionDebug. One definition, two functions: its dynamic initializer 0x142ab4f00 and its atexit
// destructor 0x142be86a0.
SettingT<GameSettingCollection> iExplosionDebug("iExplosionDebug", 0);
}   // namespace ns_atexit_iExplosionDebug
