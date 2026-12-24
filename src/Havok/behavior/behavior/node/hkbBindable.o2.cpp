// Functions of Havok/behavior/behavior/node/hkbBindable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418bab60
namespace ns_hkbBindable_collectBindables {
struct TargetObject
{
    void** vtable;
};

void hkbBindable_collectBindables(void* arg, TargetObject* target)
{
    ((void (*)(TargetObject*, void*))target->vtable[0])(target, arg);
}
}   // namespace ns_hkbBindable_collectBindables

// @f4 0x1418bab80
namespace ns_hkbBindable_copyVariablesToMembers {
class hkbBehaviorGraph;
class hkbBindable;
struct hkbSyncVariableSetup {
  char m_data[0x50];
};

class hkbVariableBindingSet : public hkReferencedObject {
public:
  struct Binding {
    char m_data[0x28];
  };
  __forceinline hkBool32 hasOutputBinding() { return m_hasOutputBinding; }
  __forceinline void initMemberOffsets(hkbBindable *bindable) {
    if (!m_initializedOffsets) {
      const int count = m_bindings.getSize();
      for (int i = 0; i < count; i++) {
        initMemberOffsetsInternal(m_bindings[i], bindable);
      }
      m_initializedOffsets = true;
    }
  }
  void copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                              bool reverse, hkbBindable *bindable,
                              hkbBehaviorGraph *rootBehavior);

private:
  void initMemberOffsetsInternal(Binding &binding, hkbBindable *bindable);
public:
  hkArray<Binding> m_bindings;
  hkInt32 m_indexOfBindingToEnable;
  hkBool m_hasOutputBinding;
  hkBool m_initializedOffsets;
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *collector);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &setup,
                                          hkbBehaviorGraph &graph,
                                          bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &setup,
                                    hkbBehaviorGraph &graph);
private:
  void cacheBindables();
public:
  static __forceinline hkBool32
  copyVariablesToMembersInternal(hkbBindable *bindable,
                                 hkbSyncVariableSetup &syncVariableSetup,
                                 hkbVariableBindingSet &variableBindingSet,
                                 hkbBehaviorGraph &rootBehavior, bool reverse) {
    variableBindingSet.initMemberOffsets(bindable);
    hkBool32 hasOutputBindings = variableBindingSet.hasOutputBinding();
    if (!reverse || hasOutputBindings) {
      variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse,
                                                bindable, &rootBehavior);
    }
    return hasOutputBindings;
  }

  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached;
  hkBool m_hasEnableChanged;
};


// src: PC_PDB_2019 0x1418bab80
hkBool32 hkbBindable::copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                                             hkbBehaviorGraph &rootBehavior,
                                             bool reverse) {
  if (!m_areBindablesCached) {
    cacheBindables();
  }
  hkBool32 hasOutputBindings = false;
  if (m_variableBindingSet) {
    hasOutputBindings = copyVariablesToMembersInternal(
        this, syncVariableSetup, *m_variableBindingSet, rootBehavior, reverse);
  }
  const int count = m_cachedBindables.getSize();
  for (int i = 0; i < count; i++) {
    hkbBindable *bindable = m_cachedBindables[i];
    hasOutputBindings |= copyVariablesToMembersInternal(
        bindable, syncVariableSetup, *bindable->m_variableBindingSet, rootBehavior, reverse);
  }
  return hasOutputBindings;
}
}   // namespace ns_hkbBindable_copyVariablesToMembers

// @f4 0x1418bad00
namespace ns_hkbBindable_copyVariableToEnable {
class hkbBindable;
class hkbBehaviorGraph;
struct hkbSyncVariableSetup;

// src: PC_PDB_2019 (hkbVariableBindingSet, the members used here)
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding
    {
        char m_data[0x28];
    };

    int getEnableIndex() const { return m_indexOfBindingToEnable; }

    __forceinline void initMemberOffsets(hkbBindable* bindable)
    {
        if (!m_initializedOffsets)
        {
            const int numBindings = m_bindings.getSize();
            for (int i = 0; i < numBindings; i++)
            {
                initMemberOffsetsInternal(m_bindings[i], bindable);
            }
            m_initializedOffsets = true;
        }
    }

    void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBindable* bindable, hkbBehaviorGraph* rootBehavior);

private:
    void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);

public:
    hkArray<Binding> m_bindings;        // 10
    int m_indexOfBindingToEnable;       // 20
    hkBool m_hasOutputBinding;          // 24
    hkBool m_initializedOffsets;        // 25
};

// src: PC_PDB_2019 (hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);

private:
    void cacheBindables();

public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 10
    hkArray<hkbBindable*> m_cachedBindables;                // 18
    hkBool m_areBindablesCached;                            // 28
    hkBool m_hasEnableChanged;                              // 29
};

// src: PC_PDB_2019 0x1418bad00
void hkbBindable::copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior)
{
    if (!m_areBindablesCached)
    {
        cacheBindables();
    }

    hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    if (bindingSet != 0 && bindingSet->getEnableIndex() != -1)
    {
        bindingSet->initMemberOffsets(this);
        bindingSet->copyVariableToEnable(syncVariableSetup, this, &rootBehavior);
    }

    const int numCachedBindables = m_cachedBindables.getSize();
    for (int i = 0; i < numCachedBindables; i++)
    {
        hkbBindable* bindable = m_cachedBindables[i];
        hkbVariableBindingSet* bs = bindable->m_variableBindingSet;
        if (bs->getEnableIndex() != -1)
        {
            bs->initMemberOffsets(bindable);
            bs->copyVariableToEnable(syncVariableSetup, bindable, &rootBehavior);
        }
    }
}
}   // namespace ns_hkbBindable_copyVariableToEnable

// @f4 0x1418bae30
namespace ns_hkbBindable_setVariableBindings {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    __forceinline hkRefPtr& operator=(T* e) {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};
class hkbVariableBindingSet : public hkReferencedObject {};
class hkbBindable {
public:
    void setVariableBindings(hkbVariableBindingSet* bindings);
    uint64_t unk00;
    uint64_t unk08;
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 10
};

// src: PC_PDB_2019 0x1418bae30
void hkbBindable::setVariableBindings(hkbVariableBindingSet* bindings) {
    m_variableBindingSet = bindings;
}
}   // namespace ns_hkbBindable_setVariableBindings

// @f4 0x1418baec0
namespace ns_hkbBindable_cacheBindables {
class hkbBindable;
class hkbVariableBindingSet;

class hkbBindableCollector
{
public:
    virtual void collectBindable(hkbBindable* bindable) = 0;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);

private:
    class CacheBindablesCollector : public hkbBindableCollector
    {
    public:
        virtual void collectBindable(hkbBindable* bindable);
        hkbBindable* m_bindable;
    };

    void cacheBindables();

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PC_PDB_2019 0x1418baec0
void hkbBindable::cacheBindables()
{
    CacheBindablesCollector collector;
    collector.m_bindable = this;
    collectBindables(collector);
    m_cachedBindables.optimizeCapacity(0, true);
    m_areBindablesCached = true;
}
}   // namespace ns_hkbBindable_cacheBindables

// @f4 0x1418baf20
namespace ns_hkbBindable_CacheBindablesCollector_collectBindable {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkbBindable_CacheBindablesCollector_collectBindable(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  if ((argument2 != value1) && (*(int64_t *)(argument2 + 0x10) != 0)) {
    if (*(uint32_t *)(value1 + 0x20) == (*(uint32_t *)(value1 + 0x24) & 0x3fffffff)) {
      hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(value1 + 0x18), (uint64_t)(8));
    }
    *(int64_t *)(*(int64_t *)(value1 + 0x18) + (int64_t)*(int *)(value1 + 0x20) * 8) = argument2;
    *(int *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1;
  }
  return;
}
}   // namespace ns_hkbBindable_CacheBindablesCollector_collectBindable

// @f4 0x1418baff0
namespace ns_hkbBindable_CacheBindablesCollector_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkbBindable_CacheBindablesCollector_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkbBindable_CacheBindablesCollector_operator_delete
