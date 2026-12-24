// Functions of bshavok/BSClothExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include <new>

// @f4 0x141da6060
namespace ns_BSClothExtraData_SaveBinary {
class hkRootLevelContainer {
public:
  struct NamedVariant {
    hkStringPtr m_name;
    hkStringPtr m_className;
    hkRefVariant m_variant;
  };
  __forceinline ~hkRootLevelContainer() {}
  hkArray<NamedVariant> m_namedVariants;
};

class NiStream;
namespace bhkStream {
unsigned int SaveBinary(NiStream &arStream, const hkRootLevelContainer &arRootContainer) throw();
}

class hclClothData;
class hkaSkeleton;
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ClothDataFunctor;
struct SkeletonFunctor;
extern BSContainer::ForEachResult lambda_044ceb00_operator_call(ClothDataFunctor *self, hclClothData *apData) throw();
extern BSContainer::ForEachResult lambda_aad48b3b_operator_call(SkeletonFunctor *self, hkaSkeleton *apSkeleton) throw();
struct ClothDataFunctor {
  hkRootLevelContainer *pContainer;
  BSContainer::ForEachResult operator()(hclClothData *apData) throw() { return lambda_044ceb00_operator_call(this, apData); }
};
struct SkeletonFunctor {
  hkRootLevelContainer *pContainer;
  BSContainer::ForEachResult operator()(hkaSkeleton *apSkeleton) throw() { return lambda_aad48b3b_operator_call(this, apSkeleton); }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct ClothArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator : BSTArrayIteratorBase {
    T *ptr;
    iterator(T *p) throw() : ptr(p) {}
    T &operator*() const throw() { return *ptr; }
    void operator++() throw() { ++ptr; }
    bool operator!=(const iterator &o) const throw() { return ptr != o.ptr; }
  };
  iterator begin() throw() { T *p = 0; if (size) p = static_cast<T *>(data); return iterator(p); }
  iterator end() throw() { return iterator(!size ? 0 : static_cast<T *>(data) + size); }
  template <class F> BSContainer::ForEachResult ForEach(F &f) throw() {
    for (T &item : *this)
      if (f(item) != BSContainer::kContinue)
        return BSContainer::kStop;
    return BSContainer::kContinue;
  }
};

template <class K> struct SetEntry {
  K key;
  SetEntry *next;
};
template <class K> struct ClothSet {
  void *hashPolicy;
  unsigned traits, capacity, freeCount, lastFree;
  SetEntry<K> *sentinel;
  void *allocator;
  SetEntry<K> *entries;
  struct iterator;
  iterator begin() const throw() {
    iterator it;
    if (entries) {
      it.last = entries + capacity;
      it.cur = entries;
      it.Skip();
    }
    return it;
  }
  iterator end() const throw() {
    iterator it;
    it.cur = it.last = entries ? entries + capacity : 0;
    return it;
  }
  template <class F> __forceinline BSContainer::ForEachResult ForEach(F &f) throw() {
    iterator it = begin();
    iterator last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != last && result == BSContainer::kContinue) {
      result = f(it.cur->key);
      ++it;
    }
    return result;
  }
  struct iterator {
    SetEntry<K> *cur, *last;
    iterator() throw() : cur(0), last(0) {}
    bool AtEmpty() const throw() { return cur < last && !cur->next; }
    void Skip() throw() {
      while (AtEmpty())
        ++cur;
    }
    bool operator!=(const iterator &o) const throw() { return cur != o.cur; }
    void operator++() throw() {
      do
        ++cur;
      while (cur < last && !cur->next);
    }
  };
};

class BSClothExtraData : public NiExtraData {
public:
  ClothArray<hkRefPtr<hclClothData> > ClothDataA;   // 18
  ClothSet<hkRefPtr<hkaSkeleton> > SkeletonSet;     // 30
  virtual void SaveBinary(NiStream &arStream);
};

// src: PC_PDB_2019 0x141da6060
void BSClothExtraData::SaveBinary(NiStream &arStream) {
  hkRootLevelContainer rootContainer;
  ClothDataFunctor clothFunctor = {&rootContainer};
  ClothDataA.ForEach(clothFunctor);
  SkeletonFunctor skeletonFunctor = {&rootContainer};
  SkeletonSet.ForEach(skeletonFunctor);
  bhkStream::SaveBinary(arStream, rootContainer);
}
}   // namespace ns_BSClothExtraData_SaveBinary

// @f4 0x141da62d0
namespace ns_BSClothExtraData_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCloth = 0x32
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class BSClothExtraData : public NiObject
{
public:
    __declspec(nothrow) BSClothExtraData();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSClothExtraData* clone, NiCloningProcess& arCloning);

private:
    char clothData[0x70];
};

// src: PC_PDB_2019 0x141da62d0
NiObject* BSClothExtraData::CreateClone(NiCloningProcess& arCloning)
{
    AutoMemContext context(kCloth);
    BSClothExtraData* clone = new BSClothExtraData;
    CopyMembers(clone, arCloning);
    return clone;
}
}   // namespace ns_BSClothExtraData_CreateClone

// @f4 0x141da6720
namespace ns_BSClothExtraData_dtor {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned n):old(etMemContextS_2){etMemContextS_2=n;}~Tag(){etMemContextS_2=old;}};
struct Array{BSTArrayHeapAllocator allocator;BSTArrayBase base;void BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(bool);void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(bool);};void BSTArrayBase_dtor(BSTArrayBase*);void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
struct World:Ref{void hclBSWorld_RemoveClothInstances(Array*);};
struct Table{void* unk00;unsigned long long kernel00,kernel08,kernel10,kernel18,kernel20;};void BSTScatterTableBase_KillTable_void_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_bool(void*,void(*)(),bool);void BSTScatterTableKernel_NoOpFunctor_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton();extern void* BSClothExtraData_vftable[];
struct Object{void** vtable;unsigned long long unk08,unk10;Array clothData;Table skeletons;Array instances;World* world;void NiExtraData_dtor();void BSClothExtraData_dtor();};
// src: PC_PDB_2019 0x141da6720
void Object::BSClothExtraData_dtor(){vtable=BSClothExtraData_vftable;{Tag tag(0x32);if(world&&instances.base.size){world->hclBSWorld_RemoveClothInstances(&instances);if(world)world->Drop();world=0;}}if(world)world->Drop();world=0;instances.BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(true);BSTArrayBase_dtor(&instances.base);BSTArrayHeapAllocator_dtor(&instances.allocator);BSTScatterTableBase_KillTable_void_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_bool(&skeletons.kernel00,BSTScatterTableKernel_NoOpFunctor_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton,true);clothData.BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(true);BSTArrayBase_dtor(&clothData.base);BSTArrayHeapAllocator_dtor(&clothData.allocator);NiExtraData_dtor();}
}   // namespace ns_BSClothExtraData_dtor

// @f4 0x141da6890
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_BSClothExtraData_CreateInstance {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
class NiAVObject;
class NiMatrix3 {
public:
  __m128 rows[3];
};
class NiTransform {
public:
  NiMatrix3 rotate;
  __m128 translateAndScale;
};
class NiQuaternion {
public:
  float w, x, y, z;
};
extern void NiQuaternion_FromRotation(NiQuaternion *, const NiMatrix3 &);
extern void hkRotationf_set(hkRotationf *, const hkQuaternionf &);
extern __m128 DirectX_g_XMMask3;
extern __declspec(thread) unsigned etMemContextS_2;
struct HeapScope {
  unsigned previous;
  HeapScope() : previous(etMemContextS_2) { etMemContextS_2 = 50; }
  ~HeapScope() { etMemContextS_2 = previous; }
};
class hclClothInstance : public hkReferencedObject {};
struct SimCloth {
  char simData[224];
  int runtime;
};
struct Options {
  unsigned m_initialState;
  bool m_setPose;
  unsigned m_poseIndex;
  hkTransformf m_transform;
};
class hclClothData {
public:
  char objectData[24];
  SimCloth **simCloths;
  int count;
};
struct InstantiationInput {
  void *methods;
  NiAVObject *pRoot3d;
  const void *skeletonSet;
  NiTransform InitialTransform;
};
struct InstantiationOutput {
  void *buffer;
};
struct InstantiationUtil {
  char setup[32];
  NiAVObject *pCloth3d;
  char MeshA[64];
};
extern void hclClothData_InstanceOptions_ctor(Options *);
extern hclClothInstance *hclClothData_createInstance(const hclClothData *, Options *);
extern void BSClothUtils_BSInstantiationInput_ctor(InstantiationInput *, NiAVObject *, void *,
                          hclClothInstance *, const NiTransform &);
extern void BSClothUtils_BSInstantiationUtil_ctor(InstantiationUtil *, NiAVObject *,
                          InstantiationInput *, InstantiationOutput *);
extern void BSClothUtils_BSInstantiationUtil_instantiate(InstantiationUtil *);
extern void BSTObjectArena_dtor_BSClothExtraData(void *);
class hclBSClothParameterizedWindAction {
public:
  char action[88];
  bool enabled;
};
extern hclBSClothParameterizedWindAction *bhkWorld_GetRandomWindActionFromPool();
extern void hclClothInstance_addAction(hclClothInstance *,
                          hclBSClothParameterizedWindAction *);
extern void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct IteratorBase {
  ~IteratorBase() {}
};
template <class T> struct ClothIter : IteratorBase {
  T *p;
  ClothIter(T *v) : p(v) {}
  T &operator*() const { return *p; }
  ClothIter &operator++() {
    ++p;
    return *this;
  }
  bool operator!=(const ClothIter &it) const { return p != it.p; }
};
template <class T> struct ClothArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ClothIter<T> begin() {
    T *p;
    if (!count.size)
      p = 0;
    else
      p = static_cast<T *>(allocator.data);
    return p;
  }
  ClothIter<T> end() {
    T *p;
    if (!count.size)
      p = 0;
    else
      p = static_cast<T *>(allocator.data) + count.size;
    return p;
  }
  void append(T value) {
    struct Functor {
      void *vtable;
      BSTArrayHeapAllocator *allocator;
    } f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &allocator};
    unsigned i = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        allocator.capacity, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (i != ~0u) {
      T *p = static_cast<T *>(allocator.data) + i;
      if (p) {
        if (value)
          value->addReference();
        new (p) T(value);
      }
    }
  }
};
class BSClothExtraData {
public:
  char extraData[24];
  ClothArray<hclClothData *> ClothDataA;
  char SkeletonSet[48];
  ClothArray<hclClothInstance *> ClothInstanceA;
  void *spClothWorld;
  bool CreateInstance(NiAVObject &, const NiTransform &, NiAVObject *);
};
// src: PC_PDB_2019 0x141da6890
bool BSClothExtraData::CreateInstance(NiAVObject &arCloth3d,
                                      const NiTransform &arRootTransf,
                                      NiAVObject *apRoot3d) {
  HeapScope scope;
  if (!ClothInstanceA.count.size) {
    for (auto cloth : ClothDataA) {
      NiQuaternion rotation;
      NiQuaternion_FromRotation(&rotation, arRootTransf.rotate);
      hkQsTransformf clothTransf;
      clothTransf.m_rotation.m_vec(0) = rotation.x;
      clothTransf.m_rotation.m_vec(1) = rotation.y;
      clothTransf.m_rotation.m_vec(2) = rotation.z;
      clothTransf.m_rotation.m_vec(3) = rotation.w;
      clothTransf.m_rotation.normalize();
      clothTransf.m_translation.m_quad =
          _mm_and_ps(arRootTransf.translateAndScale, DirectX_g_XMMask3);
      clothTransf.m_scale.m_quad = _mm_shuffle_ps(
          arRootTransf.translateAndScale, arRootTransf.translateAndScale, 255);
      Options options;
      hclClothData_InstanceOptions_ctor(&options);
      hkRotationf_set(&options.m_transform.getRotation(), clothTransf.m_rotation);
      options.m_transform.setTranslation(clothTransf.m_translation);
      bool enabled = true;
      for (int i = 0; i < cloth->count && enabled; ++i)
        enabled = cloth->simCloths[i] && cloth->simCloths[i]->runtime;
      options.m_setPose = enabled;
      options.m_poseIndex = 0;
      hclClothInstance *inst = hclClothData_createInstance(cloth, &options);
      InstantiationOutput bufferInstOut;
      InstantiationInput bufferInstInput;
      BSClothUtils_BSInstantiationInput_ctor(&bufferInstInput, apRoot3d, &SkeletonSet, inst,
                    arRootTransf);
      InstantiationUtil clothInstUtil;
      BSClothUtils_BSInstantiationUtil_ctor(&clothInstUtil, &arCloth3d, &bufferInstInput,
                    &bufferInstOut);
      BSClothUtils_BSInstantiationUtil_instantiate(&clothInstUtil);
      ClothInstanceA.append(inst);
      inst->removeReference();
      hclBSClothParameterizedWindAction *wind = bhkWorld_GetRandomWindActionFromPool();
      hclClothInstance_addAction(inst, wind);
      wind->enabled = true;
      BSTObjectArena_dtor_BSClothExtraData(clothInstUtil.MeshA);
    }
  }
  return ClothInstanceA.count.size != 0;
}
}   // namespace ns_BSClothExtraData_CreateInstance
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
