// Functions of Havok/behavior/behavior/node/hkbBindable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkbBindable.h"
#include "fields/hkbVariableBindingSet.h"

// @f4 0x1418bab60  Havok/behavior/behavior/node/hkbBindable.cpp:19
struct TargetObject
{
    void** vtable;
};

void hkbBindable_collectBindables(void* arg, TargetObject* target)
{
    ((void (*)(TargetObject*, void*))target->vtable[0])(target, arg);
}

// @f4 0x1418bab80  Havok/behavior/behavior/node/hkbBindable.cpp:35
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

// @f4 0x1418bad00  Havok/behavior/behavior/node/hkbBindable.cpp:63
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

// @f4 0x1418bae30  Havok/behavior/behavior/node/hkbBindable.cpp:85
namespace ns_hkbBindable_setVariableBindings {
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

// @f4 0x1418baec0  Havok/behavior/behavior/node/hkbBindable.cpp:90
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
        hkbBindable* m_rootBindable;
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
    collector.m_rootBindable = this;
    collectBindables(collector);
    m_cachedBindables.optimizeCapacity(0, true);
    m_areBindablesCached = true;
}

// @f4 0x1418baf20  Havok/behavior/behavior/node/hkbBindable.cpp:24
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkbBindable_CacheBindablesCollector_collectBindable(int64_t self,int64_t bindable)
{
  int64_t rootBindable = *(int64_t *)(self + 8);
  if ((bindable != rootBindable) && (*(int64_t *)&((fields::hkbBindable *)bindable)->m_variableBindingSet_m_pntr != 0)) {
    if (*(uint32_t *)(rootBindable + 0x20) == (*(uint32_t *)(rootBindable + 0x24) & 0x3fffffff)) {
      hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(rootBindable + 0x18), (uint64_t)(8));
    }
    *(int64_t *)(*(int64_t *)(rootBindable + 0x18) + (int64_t)*(int *)(rootBindable + 0x20) * 8) = bindable;
    ++*(int *)(rootBindable + 0x20);
  }
}

// @f4 0x1418baff0  Havok/behavior/behavior/node/hkbBindable.h:108
namespace ns_hkbBindable_CacheBindablesCollector_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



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

// @f4 0x1418bb030  Havok/behavior/behavior/node/hkbBindable.h:22
namespace ns_hkbBindableCollector_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbBindableCollector_operator_delete(int64_t p)
{
  int64_t memoryRouter;

  if (p != 0) {
    memoryRouter = (int64_t)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    (*(hkMemoryAllocator **)(memoryRouter + 0x58))->blockFree((void *)p, 8);
  }
}
}   // namespace ns_hkbBindableCollector_operator_delete

// @f4 0x1418bb070  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbVariableBindingSet_operator_assign_hkbBindable {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418bb070
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbVariableBindingSet_operator_assign_hkbBindable

// @f4 0x1418bb120
namespace ns_hkbBindable_CacheBindablesCollector_scalar_deleting_dtor {
extern uint8_t hkbBindableCollector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkbBindable_CacheBindablesCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t memoryRouter;

  *argument1 = reinterpret_cast<uint64_t>(hkbBindableCollector_vftable);
  if ((argument2 & 1) != 0) {
    memoryRouter = (int64_t)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    (*(hkMemoryAllocator **)(memoryRouter + 0x58))->blockFree((void *)argument1, 0x10);
  }
  return argument1;
}
}   // namespace ns_hkbBindable_CacheBindablesCollector_scalar_deleting_dtor

// @f4 0x1418bb160
namespace ns_hkbBindableCollector_scalar_deleting_dtor {
extern uint8_t hkbBindableCollector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkbBindableCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t memoryRouter;

  *argument1 = reinterpret_cast<uint64_t>(hkbBindableCollector_vftable);
  if ((argument2 & 1) != 0) {
    memoryRouter = (int64_t)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    (*(hkMemoryAllocator **)(memoryRouter + 0x58))->blockFree((void *)argument1, 8);
  }
  return argument1;
}
}   // namespace ns_hkbBindableCollector_scalar_deleting_dtor

// @f4 0x1418bb1a0  Havok/common/base/container/array/hkarray.inl:192
template void hkArrayBase<hkbBindable*>::_optimizeCapacity(hkMemoryAllocator&, int, unsigned int);

// @f4 0x1418bb210  Havok/common/base/container/array/hkarray.inl:274
template void hkArrayBase<hkbBindable*>::_pushBack(hkMemoryAllocator&, hkbBindable* const&);

// @f4 0x1418bb260  Havok/behavior/behavior/node/hkbBindable.inl:74
struct hkbVariableBindingSet
{
    char pad0[0x25];
    char m_initializedOffsets; // +0x25
};

extern void hkbVariableBindingSet_copyVariableToEnable(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbVariableBindingSet_initMemberOffsetsInternal(uint64_t, uint64_t, uint64_t);

void hkbBindable_copyVariableToEnableInternal(uint64_t bindable,uint64_t syncVariableSetup,int64_t variableBindingSet,uint64_t rootBehavior)
{
  fields::hkbVariableBindingSet* pHkbVariableBindingSet = reinterpret_cast<fields::hkbVariableBindingSet*>(variableBindingSet);
  uint64_t value1;
  int64_t index;

  if (pHkbVariableBindingSet->m_indexOfBindingToEnable != -1) {
    if (reinterpret_cast<hkbVariableBindingSet*>(variableBindingSet)->m_initializedOffsets == '\0') {
      if (0 < (int)reinterpret_cast<uint32_t&>(pHkbVariableBindingSet->m_bindings_m_size)) {
        index = 0;
        value1 = (uint64_t)reinterpret_cast<uint32_t&>(pHkbVariableBindingSet->m_bindings_m_size);
        do {
          hkbVariableBindingSet_initMemberOffsetsInternal((uint64_t)(variableBindingSet), (uint64_t)(reinterpret_cast<int64_t&>(pHkbVariableBindingSet->m_bindings_m_data) + index), bindable);
          index += 0x28;
          --value1;
        } while (value1 != 0);
      }
      reinterpret_cast<hkbVariableBindingSet*>(variableBindingSet)->m_initializedOffsets = 1;
    }
    hkbVariableBindingSet_copyVariableToEnable((uint64_t)(variableBindingSet), syncVariableSetup, bindable, rootBehavior);
  }
}

// @f4 0x1418bb2f0  Havok/behavior/behavior/node/hkbBindable.inl:56
namespace ns_hkbBindable_copyVariablesToMembersInternal {
struct hkbSyncVariableSetup;
class hkbBehaviorGraph;
class hkbBindable;


template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hkbVariableBindingSet
{
public:
	struct Binding { uint8_t raw[0x28]; };
	void copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, bool reverse, hkbBindable* rootBindable, hkbBehaviorGraph* rootBehavior);
private:
	void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);
public:
	uint8_t unk00[0x10];
	hkArray<Binding> m_bindings;      // 10
	int m_indexOfBindingToEnable;     // 20
	hkBool m_hasOutputBinding;        // 24
	hkBool m_initializedOffsets;      // 25
	friend class hkbBindable;
};

class hkbBindable
{
public:
	static unsigned int copyVariablesToMembersInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior, bool reverse);
};

// src: PC_PDB_2019 0x1418bb2f0
unsigned int hkbBindable::copyVariablesToMembersInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior, bool reverse)
{
	unsigned int hasOutputBinding = 0;
	if (!variableBindingSet.m_initializedOffsets) {
		const int numBindings = variableBindingSet.m_bindings.m_size;
		for (int i = 0; i < numBindings; i++)
			variableBindingSet.initMemberOffsetsInternal(variableBindingSet.m_bindings.m_data[i], bindable);
		variableBindingSet.m_initializedOffsets = true;
	}
	hasOutputBinding = variableBindingSet.m_hasOutputBinding;
	if (!reverse || hasOutputBinding)
		variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse, bindable, &rootBehavior);
	return hasOutputBinding;
}
}   // namespace ns_hkbBindable_copyVariablesToMembersInternal

// @f4 0x1418bb3e0  Havok/behavior/behavior/variables/hkbVariableBindingSet.inl:85
extern void hkbVariableBindingSet_initMemberOffsetsInternal(uint64_t, uint64_t, uint64_t);

void hkbVariableBindingSet_initMemberOffsets(int64_t self,uint64_t bindable)
{
  uint64_t value1;
  int64_t index;

  if (((fields::hkbVariableBindingSet *)self)->m_initializedOffsets_m_bool == '\0') {
    if (0 < (int)*(uint32_t *)&((fields::hkbVariableBindingSet *)self)->m_bindings_m_size) {
      index = 0;
      value1 = (uint64_t)*(uint32_t *)&((fields::hkbVariableBindingSet *)self)->m_bindings_m_size;
      do {
        hkbVariableBindingSet_initMemberOffsetsInternal((uint64_t)(self), (uint64_t)(*(int64_t *)&((fields::hkbVariableBindingSet *)self)->m_bindings_m_data + index), bindable);
        index += 0x28;
        --value1;
      } while (value1 != 0);
    }
    *(uint8_t *)&((fields::hkbVariableBindingSet *)self)->m_initializedOffsets_m_bool = 1;
  }
}

// @f4 0x1418bb450  Havok/common/base/container/array/hkarray.h:344
template void hkArray<hkbBindable*, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);

// @f4 0x1418bb4c0  Havok/common/base/container/array/hkarray.h:345
template void hkArray<hkbBindable*, hkContainerHeapAllocator>::pushBack(hkbBindable* const&);
