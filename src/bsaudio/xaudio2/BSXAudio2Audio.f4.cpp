// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xaudio2.h>
#include <Windows.h>
#include <x3daudio.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"

// @f4 0x141af1160
namespace ns_BSXAudio2Audio_GetGameSound {
extern "C" {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

} // namespace BSResource

class BSGameSound {
public:
    virtual ~BSGameSound();
    uint8_t Pad08[192];
};

class BSXAudio2GameSound : public BSGameSound {
public:
    BSXAudio2GameSound(const BSResource::ID& arFile);
    uint8_t PadC8[0x248 - 200];
};

class BSAudio {
public:
    virtual ~BSAudio();
    virtual void Slot1();
    virtual void Slot2();
    uint8_t Pad08[16];
};

class BSXAudio2Audio : public BSAudio {
protected:
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);

private:
    unsigned char X3DInstance[20];
};

struct AutoMemContext {
    uint32_t uiOldContext;

    AutoMemContext(uint32_t auiContext) {
        uiOldContext = etMemContextS_2;
        etMemContextS_2 = auiContext;
    }

    ~AutoMemContext() {
        etMemContextS_2 = uiOldContext;
    }
};

// src: PC_PDB_2019 0x141af1160
BSGameSound* BSXAudio2Audio::GetGameSound(const BSResource::ID& arFile) {
    AutoMemContext context(0x2F);
    void* mem = MemoryManager::GetSingleton()->Allocate(sizeof(BSXAudio2GameSound), 0, false);
    if (mem) {
        return new (mem) BSXAudio2GameSound(arFile);
    }
    return 0;
}
}   // namespace ns_BSXAudio2Audio_GetGameSound

// @f4 0x141af1210
namespace ns_BSXAudio2Audio_ReleaseGameSound {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Object
{
    virtual void v0();
    virtual void* Delete(uint32_t flags);
};

struct Audio
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void BSXAudio2Audio_ReleaseGameSound(Object* object);
};

void Audio::BSXAudio2Audio_ReleaseGameSound(Object* object)
{
    ScopedMemoryContext scope(0x2f);
    if (object)
        object->Delete(1);
}
}   // namespace ns_BSXAudio2Audio_ReleaseGameSound

// @f4 0x141af13c0
namespace ns_BSXAudio2Audio_ReleaseSourceVoice {
enum MEM_CONTEXT { kAudioContext = 47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int)
        : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSXAudio2Audio {
public:
    void ReleaseSourceVoice(IXAudio2SourceVoice* voice);
};

// src: PC_PDB_2019 0x141af13c0
void BSXAudio2Audio::ReleaseSourceVoice(IXAudio2SourceVoice* voice)
{
    AutoMemContext context(kAudioContext, false, __FILE__, __LINE__);
    if (voice)
        voice->DestroyVoice();
}
}   // namespace ns_BSXAudio2Audio_ReleaseSourceVoice

// @f4 0x141af14d0
namespace ns_BSXAudio2Audio_Init {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kAudioContext = 46 };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSXAudio2AudioListener {
public:
    BSXAudio2AudioListener();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

private:
    char baseState[0x48];

public:
    X3DAUDIO_LISTENER listener;
};

class BSXAudio2GameSound {
public:
    static void SetupDefaultOutputMatrices();
};

struct MasteringDevice {
    char deviceState[0x128];
    unsigned int channelMask;
    unsigned int channelCount;
};

class BSXAudio2Audio {
public:
    virtual bool Init();

private:
    BSXAudio2AudioListener* listener;
    unsigned int channelCount;
    bool initialized;
    __declspec(align(4)) X3DAUDIO_HANDLE audio3D;
};

extern "C" HMODULE hXAudio2Dll;
extern "C" MasteringDevice* spMainGraph;
extern "C" BSXAudio2Audio* BSXAudio2GameSound_pAudioImplementation;
extern "C" X3DAUDIO_LISTENER* BSXAudio2GameSound_pXAudioListener;
extern "C" bool CreateGraphs();

// src: PC_PDB_2019 0x141af14d0
bool BSXAudio2Audio::Init()
{
    AutoMemContext context(kAudioContext);
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (!hXAudio2Dll)
        hXAudio2Dll = LoadLibraryA("XAudio2_7.dll");

    const bool success = CreateGraphs();
    if (success) {
        channelCount = spMainGraph->channelCount;
        X3DAudioInitialize(spMainGraph->channelMask, 24041.564453125f, audio3D);
        initialized = true;
        BSXAudio2AudioListener* newListener = new BSXAudio2AudioListener;
        listener = newListener;
        BSXAudio2GameSound_pAudioImplementation = this;
        BSXAudio2GameSound_pXAudioListener = &newListener->listener;
        BSXAudio2GameSound::SetupDefaultOutputMatrices();
    }
    return success;
}
}   // namespace ns_BSXAudio2Audio_Init

// @f4 0x141af1600
namespace ns_BSXAudio2Audio_Shutdown {
extern "C" {
    __declspec(dllimport) int __stdcall FreeLibrary(void* hLibModule);
    __declspec(dllimport) void __stdcall CoUninitialize();
}

extern __declspec(thread) uint32_t etMemContextS_2;

struct BSAutoMemContext {
    uint32_t prev;
    BSAutoMemContext(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~BSAutoMemContext() {
        etMemContextS_2 = prev;
    }
};

struct IXAudio2Stub {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void StopEngine() = 0;
};

struct IXAudio2VoiceStub {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14(int) = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void DestroyVoice() = 0;
};

struct BSXAudio2Graph {
    void* vftable;
    IXAudio2Stub* pXAudio2;
};

extern void BSXAudio2Graph_scalar_deleting_dtor(BSXAudio2Graph*, uint32_t);

struct BSXAudio2Monitor {
    IXAudio2VoiceStub* pVoice0;
    IXAudio2VoiceStub* pVoice1;
};

template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t capacity;
    union {
        T* heap;
        T inlineData[N];
    };
    uint32_t size;

    T* data() {
        if (!size) {
            return 0;
        }
        return (capacity & 0x80000000) ? inlineData : heap;
    }
    T* begin() {
        return data();
    }
    T* end() {
        return !size ? 0 : data() + size;
    }
};

extern BSTSmallArray<BSXAudio2Monitor, 8> ActiveMonitorsA_2;
extern BSTSmallArray<BSXAudio2Monitor, 8> InactiveMonitorsA_2;
extern void* hXAudio2Dll;
extern BSXAudio2Graph* spMainGraph;
extern BSXAudio2Graph* spProtectedGraph;

class BSAudio {
public:
    virtual ~BSAudio();
    virtual void Slot1();
    virtual void Shutdown();

    uint8_t pad08[0x0C];
    bool bInitialized;
    uint8_t pad15[3];
};

class BSXAudio2Audio : public BSAudio {
public:
    virtual void Shutdown();

    uint8_t X3DInstance[20];
    uint8_t pad2C[4];
};

// src: PC_PDB_2019 0x141af1600
void BSXAudio2Audio::Shutdown() {
    BSAutoMemContext memCtx(0x2E);

    if (spMainGraph && spMainGraph->pXAudio2) {
        spMainGraph->pXAudio2->StopEngine();
    }
    if (spProtectedGraph && spProtectedGraph->pXAudio2) {
        spProtectedGraph->pXAudio2->StopEngine();
    }

    for (BSXAudio2Monitor* it = ActiveMonitorsA_2.begin(), *end = ActiveMonitorsA_2.end(); it != end; ++it) {
        if (it->pVoice1) {
            it->pVoice1->DestroyVoice();
        }
        IXAudio2VoiceStub* pVoice0 = it->pVoice0;
        if (pVoice0) {
            pVoice0->Slot14(1);
        }
    }

    for (BSXAudio2Monitor* it = InactiveMonitorsA_2.begin(), *end = InactiveMonitorsA_2.end(); it != end; ++it) {
        if (it->pVoice1) {
            it->pVoice1->DestroyVoice();
        }
        IXAudio2VoiceStub* pVoice0 = it->pVoice0;
        if (pVoice0) {
            pVoice0->Slot14(1);
        }
    }

    if (spMainGraph) {
        BSXAudio2Graph* p = spMainGraph;
        spMainGraph = 0;
        BSXAudio2Graph_scalar_deleting_dtor(p, 1);
    }
    if (spProtectedGraph) {
        BSXAudio2Graph* p = spProtectedGraph;
        spProtectedGraph = 0;
        BSXAudio2Graph_scalar_deleting_dtor(p, 1);
    }

    if (hXAudio2Dll) {
        FreeLibrary(hXAudio2Dll);
        hXAudio2Dll = 0;
    }

    CoUninitialize();
    bInitialized = false;
}
}   // namespace ns_BSXAudio2Audio_Shutdown

// @f4 0x141af1880
namespace ns_BSXAudio2Audio_CreateMonitor {
struct MonitorAPO {
  struct Methods {
    void *operations[14];
    void (*destroy)(MonitorAPO *, unsigned);
  } *methods;
  char state[40];
  __int64 accumulated;
  unsigned samples;
  float decay;
};
struct Voice {
  struct Methods {
    void *ops[16];
    long (*setOutputMatrix)(Voice *, Voice *, unsigned, unsigned, const float *,
                            unsigned);
  } *methods;
};
struct Monitor {
  MonitorAPO *effect;
  Voice *voice;
};
struct EffectDescriptor {
  MonitorAPO *effect;
  int enabled;
  unsigned channels;
};
struct EffectChain {
  unsigned count;
  // The audio API places the descriptor pointer immediately after the count.
  unsigned char effectDescriptors[sizeof(EffectDescriptor *)];
  EffectChain(unsigned n, EffectDescriptor *descriptors) : count(n) {
    memcpy(effectDescriptors, &descriptors, sizeof(descriptors));
  }
};
struct Engine {
  struct Methods {
    void *ops[9];
    long (*createSubmixVoice)(Engine *, Voice **, unsigned, unsigned, unsigned,
                              unsigned, void *, const EffectChain *);
  } *methods;
};
struct Backend {
  void *context;
  Engine *engine;
};
extern Backend *spMainGraph;
extern BSSpinLock MonitorLock_2;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern MonitorAPO *MonitorAPO_ctor(void *, float);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned);
struct BSScrapArrayAllocator {
  void *pool;
  float *data;
  unsigned capacity;
  void Deallocate();
};
struct Functor {
  const void *table;
  void *allocator;
};
struct ScrapFloats : BSScrapArrayAllocator, BSTArrayBase {
  explicit ScrapFloats(unsigned count) {
    pool = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(static_cast<BSTArrayBase *>(this));
    size = 0;
    Functor reserve = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable,
                       static_cast<BSScrapArrayAllocator *>(this)};
    if (BSTArrayBase_InitialReserve(static_cast<BSTArrayBase *>(this), &reserve, count,
                      sizeof(float)) &&
        count)
      size = count;
    memset(data, 0, count * sizeof(float));
  }
  ~ScrapFloats() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase *>(this));
  }
};
struct MonitorArray {
  unsigned capacity : 31;
  unsigned isLocal : 1;
  union {
    Monitor *allocated;
    Monitor local[8];
  };
  BSTArrayBase base;
  Monitor *data() { return isLocal ? local : allocated; }
};
extern MonitorArray InactiveMonitorsA_2, ActiveMonitorsA_2;
class BSXAudio2Audio {
public:
  virtual unsigned CreateMonitor(float afDecayHalflife);
  char format[8];
  unsigned channels;
  unsigned speakerMask;
  unsigned char X3DInstance[20];
};

// src: PC_PDB_2019 0x141af1880
unsigned BSXAudio2Audio::CreateMonitor(float afDecayHalflife) {
  unsigned index = ~0u;
  BSAutoLock<BSSpinLock> lock(MonitorLock_2);
  bool created = true;
  Monitor newMonitor;
  if (InactiveMonitorsA_2.base.size) {
    newMonitor = InactiveMonitorsA_2.data()[0];
    MonitorAPO *monitor = newMonitor.effect;
    monitor->accumulated = 0;
    monitor->samples = 0;
    monitor->decay = afDecayHalflife > 0.001f ? afDecayHalflife : 0.001f;
    const unsigned size = InactiveMonitorsA_2.base.size;
    unsigned last = size - 1;
    unsigned move = last < 1 ? last : 1;
    unsigned source = size - move;
    InactiveMonitorsA_2.base.MoveItems(InactiveMonitorsA_2.data(), 0, source, move,
                                 sizeof(Monitor));
    --InactiveMonitorsA_2.base.size;
  } else {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MonitorAPO), 0, false);
    newMonitor.effect = storage ? MonitorAPO_ctor(storage, afDecayHalflife) : 0;
    EffectDescriptor effectsA = {newMonitor.effect, 1, 1};
    EffectChain effectChain(1, &effectsA);
    Engine *engine = spMainGraph->engine;
    if (engine->methods->createSubmixVoice(engine, &newMonitor.voice, 1, 48000,
                                           0, ~0u, 0, &effectChain) < 0) {
      if (newMonitor.effect)
        newMonitor.effect->methods->destroy(newMonitor.effect, 1);
      created = false;
    }
  }
  if (created) {
    ScrapFloats outputMatrix(channels);
    newMonitor.voice->methods->setOutputMatrix(newMonitor.voice, 0, 1, channels,
                                               outputMatrix.data, 0);
    for (unsigned i = 0; i < ActiveMonitorsA_2.base.size && index == ~0u; ++i) {
      if (!ActiveMonitorsA_2.data()[i].effect) {
        ActiveMonitorsA_2.data()[i] = newMonitor;
        index = i;
      }
    }
    if (index > ActiveMonitorsA_2.base.size) {
      Functor functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable, &ActiveMonitorsA_2};
      index = ActiveMonitorsA_2.base.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
          ActiveMonitorsA_2.capacity, sizeof(Monitor));
      if (index != ~0u) {
        Monitor *dest = ActiveMonitorsA_2.data() + index;
        if (dest)
          *dest = newMonitor;
      }
    }
  }
  return index;
}
}   // namespace ns_BSXAudio2Audio_CreateMonitor

// @f4 0x141af1c20
namespace ns_BSXAudio2Audio_ReleaseMonitor {
namespace {
class XAudio2Monitor {
public:
    void* pSourceVoice;
    void* pCallback;
};
}

// BSTSmallArray<XAudio2Monitor, 8>: the capacity's top bit marks the inline storage.
class XAudio2MonitorArray {
public:
    XAudio2Monitor* GetData() { return bLocal ? reinterpret_cast<XAudio2Monitor*>(acLocal) : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        XAudio2Monitor* pHeap;
        char acLocal[8 * sizeof(XAudio2Monitor)];
    };
    uint32_t uiSize;
};

extern BSSpinLock MonitorLock_2;              // MonitorLock
extern XAudio2MonitorArray ActiveMonitorsA_2;     // ActiveMonitorsA
extern unsigned char InactiveMonitorsA_2[];         // InactiveMonitorsA
void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Add(void* apArray, XAudio2Monitor* apMonitor);  // BSTArray<XAudio2Monitor,...>::Add

class BSXAudio2Audio {
public:
    virtual void ReleaseMonitor(uint32_t auiMonitorID);
};

// src: PC_PDB_2019 0x141af1c20
void BSXAudio2Audio::ReleaseMonitor(uint32_t auiMonitorID)
{
    BSAutoLock<BSSpinLock> kLock(MonitorLock_2);
    if (auiMonitorID < ActiveMonitorsA_2.uiSize) {
        if (ActiveMonitorsA_2.GetData()[auiMonitorID].pSourceVoice && ActiveMonitorsA_2.GetData()[auiMonitorID].pCallback) {
            BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Add(InactiveMonitorsA_2, &ActiveMonitorsA_2.GetData()[auiMonitorID]);
            ActiveMonitorsA_2.GetData()[auiMonitorID].pSourceVoice = nullptr;
            ActiveMonitorsA_2.GetData()[auiMonitorID].pCallback = nullptr;
        }
    }
}
}   // namespace ns_BSXAudio2Audio_ReleaseMonitor

// @f4 0x141af1e60
namespace ns_BSXAudio2Audio_InitSDM {
extern __declspec(align(8)) char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    static unsigned int Hash(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return hash;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Growth>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::Entry* entries, unsigned int hash, const typename Traits::KeyType& key,
        const typename Traits::ValueType& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        const unsigned int hash = Traits::Hash::Hash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();
    unsigned char storage[0xd8];
    typename Traits::Entry* entries;
};

template <class Key, class Value, unsigned int Capacity, template <class> class HashPolicy>
class BSTStaticHashMapBase
{
public:
    template <class Entry> struct Allocator;
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, HashPolicy<Key>, Allocator<Entry>, 8> Traits;
    typedef BSTScatterTableBase<Traits> Table;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int Capacity, template <class> class Singleton = BSTSingletonImplicit>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, Capacity, Singleton>>
{
public:
    typedef Key KeyType;
    typedef Creator CreatorType;
    typedef BSTStaticHashMapBase<Key, const Creator*, Capacity, BSTScatterTableDefaultHashPolicy> CreatorMap;

    void Register(const Key& key, const Creator* creator) { creators.SetAt(key, creator); }

private:
    unsigned __int64 state;
    typename CreatorMap::Table creators;
};

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() = 0;
    virtual Product* Create() const = 0;
    virtual void Destroy(Product* product) const = 0;
};

template <class Derived, class Product>
struct BSTDerivedCreator : IBSTCreator<Product>
{
    Product* Create() const override;
    void Destroy(Product* product) const override;
};

template <class Key, class Product, unsigned int Capacity>
class BSTCreateFactoryManager : public BSTFactoryManager<Key, IBSTCreator<Product>, Capacity>
{
public:
    typedef Product ProductType;
};

template <class Creator, class Factory>
class AutoRegisterFactory : public Creator
{
public:
    explicit AutoRegisterFactory(typename Factory::KeyType& key) { Factory::QInstance().Register(key, this); }
    virtual ~AutoRegisterFactory();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory);
};

template <class Derived, class Factory>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Derived, typename Factory::ProductType>, Factory>
{
    explicit AutoRegisterCreator(typename Factory::KeyType& key)
        : AutoRegisterFactory<BSTDerivedCreator<Derived, typename Factory::ProductType>, Factory>(key)
    {}
};

class BSAudio;
class BSXAudio2Audio
{
public:
    static void InitSDM();
};

typedef BSTCreateFactoryManager<BSFixedString, BSAudio, 4> AudioFactory;
typedef AutoRegisterCreator<BSXAudio2Audio, AudioFactory> AudioRegistration;
extern AudioRegistration* registerBSXAudio2Audio;
extern BSFixedString XAudio2Name;

// src: PC_PDB_2019 0x141af1e60
void BSXAudio2Audio::InitSDM()
{
    registerBSXAudio2Audio = new AudioRegistration(XAudio2Name);
}
}   // namespace ns_BSXAudio2Audio_InitSDM
