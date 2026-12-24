// Functions of Havok/behavior/utilities/utils/hkbProjectAssetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1419930e0
namespace ns_hkbProjectAssetManager_getAnimationBindingSetInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkMapBase_getWithDefault_u_int64_u_int64(void*, void*, int);

void hkbProjectAssetManager_getAnimationBindingSetInfo(Object* apArg1, void* apArg2)
{
    hkMapBase_getWithDefault_u_int64_u_int64(&apArg1->m58, apArg2, 0);
}
}   // namespace ns_hkbProjectAssetManager_getAnimationBindingSetInfo

// @f4 0x141993210
namespace ns_hkbProjectAssetManager_unlinkBehavior {
extern void hkbBehaviorLinkingUtils_unlinkBehavior(uint64_t);

void hkbProjectAssetManager_unlinkBehavior(uint64_t argument1,int64_t argument2)
{
  if ((argument2 == 0) || (*(char *)(argument2 + 0x1ab) == '\0')) {
    return;
  }
  hkbBehaviorLinkingUtils_unlinkBehavior((uint64_t)(argument2));
  return;
}
}   // namespace ns_hkbProjectAssetManager_unlinkBehavior

// @f4 0x141993230
namespace ns_hkMath_max2_int_int_hkbProjectAssetManager {
int hkMath_max2_int_int_hkbProjectAssetManager(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_int_int_hkbProjectAssetManager

// @f4 0x141993240
namespace ns_hkPointerMap_LoadCast_hkbProjectAssetManager {
// src: PC_PDB_2019 0x141993240  static unsigned __int64 hkPointerMap<hkbAnimationBindingSet const*,hkbProjectAssetManager::AnimationBindingSetInfo*,hkContainerHeapAllocator>::StoreCast<hkbProjectAssetManager::AnimationBindingSetInfo*>(hkbProjectAssetManager::AnimationBindingSetInfo* t)
struct hkPointerMap_LoadCast_hkbProjectAssetManager
{
    hkPointerMap_LoadCast_hkbProjectAssetManager();
};

hkPointerMap_LoadCast_hkbProjectAssetManager::hkPointerMap_LoadCast_hkbProjectAssetManager()
{
}
}   // namespace ns_hkPointerMap_LoadCast_hkbProjectAssetManager

// @f4 0x141993250
namespace ns_hkPointerMap_LoadCast_hkbProjectAssetManager_2 {
// src: PC_PDB_2019 0x141993250  static hkbAnimationBindingSet const* hkPointerMap<hkbAnimationBindingSet const*,hkbProjectAssetManager::AnimationBindingSetInfo*,hkContainerHeapAllocator>::LoadCast<hkbAnimationBindingSet const*>(unsigned __int64 s)
struct hkPointerMap_LoadCast_hkbProjectAssetManager_2
{
    hkPointerMap_LoadCast_hkbProjectAssetManager_2();
};

hkPointerMap_LoadCast_hkbProjectAssetManager_2::hkPointerMap_LoadCast_hkbProjectAssetManager_2()
{
}
}   // namespace ns_hkPointerMap_LoadCast_hkbProjectAssetManager_2

// @f4 0x141993260
namespace ns_hkPointerMap_StoreCast_hkbProjectAssetManager_AnimationBindingSetInfo {
// src: PC_PDB_2019 0x141993260  hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>::hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>()
struct hkPointerMap_StoreCast_hkbProjectAssetManager_AnimationBindingSetInfo
{
    hkPointerMap_StoreCast_hkbProjectAssetManager_AnimationBindingSetInfo();
};

hkPointerMap_StoreCast_hkbProjectAssetManager_AnimationBindingSetInfo::hkPointerMap_StoreCast_hkbProjectAssetManager_AnimationBindingSetInfo()
{
}
}   // namespace ns_hkPointerMap_StoreCast_hkbProjectAssetManager_AnimationBindingSetInfo

// @f4 0x141993270
namespace ns_hkPointerMap_StoreCast_hkbAnimationBindingSet {
// src: PC_PDB_2019 0x141993270  static unsigned __int64 hkPointerMap<hkbAnimationBindingSet const*,hkbProjectAssetManager::AnimationBindingSetInfo*,hkContainerHeapAllocator>::StoreCast<hkbAnimationBindingSet const*>(hkbAnimationBindingSet const* t)
struct hkPointerMap_StoreCast_hkbAnimationBindingSet
{
    hkPointerMap_StoreCast_hkbAnimationBindingSet();
};

hkPointerMap_StoreCast_hkbAnimationBindingSet::hkPointerMap_StoreCast_hkbAnimationBindingSet()
{
}
}   // namespace ns_hkPointerMap_StoreCast_hkbAnimationBindingSet

// @f4 0x141993280
namespace ns_hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor {
// src: PC_PDB_2019 0x141993280  hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>::hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>()
struct hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor
{
    hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor();
};

hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor::hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor()
{
}
}   // namespace ns_hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor

// @f4 0x141993290
namespace ns_hkPointerMap_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkPointerMap_ctor(Object* apArg1)
{
    apArg1->mc = 0xffffffff;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkPointerMap_ctor

// @f4 0x1419932b0
namespace ns_hkRefPtr_hkbAssetLoader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hkbAssetLoader_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkRefPtr_hkbAssetLoader_ctor

// @f4 0x1419932c0
namespace ns_hkRefPtr_hkbCharacterSetup_ctor {
// A reference-counted object: the reference count in the low 16 bits, the memory size and flags in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		long oldValue;
		long newValue;
		do {
			oldValue = m_memSizeAndRefCount;
			newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
		} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

class hkbCharacterSetup : public hkReferencedObject
{
};

// A smart pointer holding one reference to a Havok object.
template <class T>
class hkRefPtr
{
public:
	hkRefPtr(T* e);

	T* m_pntr;  // 00
};

template <class T>
hkRefPtr<T>::hkRefPtr(T* e)
{
	if (e && e->getMemorySizeAndFlags() != 0) {
		e->addReference();
		m_pntr = e;
	} else {
		m_pntr = e;
	}
}

// src: PC_PDB_2019 0x1419932c0
template hkRefPtr<hkbCharacterSetup>::hkRefPtr(hkbCharacterSetup* e);
}   // namespace ns_hkRefPtr_hkbCharacterSetup_ctor

// @f4 0x141993310
namespace ns_hkRefPtr_hkbRagdollInterface_ctor {
// A reference-counted object: the reference count in the low 16 bits, the memory size and flags in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		long oldValue;
		long newValue;
		do {
			oldValue = m_memSizeAndRefCount;
			newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
		} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

class hkbRagdollInterface : public hkReferencedObject
{
};

// A smart pointer holding one reference to a Havok object.
template <class T>
class hkRefPtr
{
public:
	hkRefPtr(T* e);

	T* m_pntr;  // 00
};

template <class T>
hkRefPtr<T>::hkRefPtr(T* e)
{
	if (e && e->getMemorySizeAndFlags() != 0) {
		e->addReference();
		m_pntr = e;
	} else {
		m_pntr = e;
	}
}

// src: PC_PDB_2019 0x141993310
template hkRefPtr<hkbRagdollInterface>::hkRefPtr(hkbRagdollInterface* e);
}   // namespace ns_hkRefPtr_hkbRagdollInterface_ctor

// @f4 0x141993360
namespace ns_hkRefPtr_hkbScriptAssetLoader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hkbScriptAssetLoader_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkRefPtr_hkbScriptAssetLoader_ctor

// @f4 0x141993370
namespace ns_hkStorageStringMap_ctor_hkbProjectAssetManager {
// src: PC_PDB_2019 0x141993370

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectAssetManager
{
public:
    struct ProjectDependencies
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStorageStringMap();
};

template<class T, class Alloc>
hkStorageStringMap<T, Alloc>::hkStorageStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_ctor_hkbProjectAssetManager

// @f4 0x141993390
namespace ns_hkStorageStringMap_ctor_hkbProjectAssetManager_2 {
class hkStringMapOperations
{
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* pThis, hkStringMapOperations operations);

void* hkStorageStringMap_ctor(void* pThis)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace ns_hkStorageStringMap_ctor_hkbProjectAssetManager_2

// @f4 0x1419933b0
namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1419933b0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStorageStringMap();
};

template<class T, class Alloc>
hkStorageStringMap<T, Alloc>::hkStorageStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStorageStringMap<hkbProjectData *, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_ctor

// @f4 0x1419933d0
namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_ctor {
// src: REASONED - the pack's template-constructor name is already bound to a sibling instantiation
// (Q6), so this default constructor is submitted under a stand-in class name. Semantically it is
// hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::hkStorageStringMap().

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

class hkStorageStringMapProjectData : public hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
{
public:
    hkStorageStringMapProjectData();
};

hkStorageStringMapProjectData::hkStorageStringMapProjectData()
    : hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>(hkStringMapOperations())
{
}
}   // namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_ctor

// @f4 0x1419933f0
namespace ns_hkStringMap_ctor_hkbProjectAssetManager {
// src: PC_PDB_2019 0x1419933f0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectAssetManager
{
public:
    struct ProjectDependencies
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_ctor_hkbProjectAssetManager

// @f4 0x141993410
namespace ns_hkStringMap_ctor_hkbProjectAssetManager_2 {
// src: PC_PDB_2019 0x141993410

struct hkStringMapOperations {
};

struct hkContainerHeapAllocator {
};

extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* p, hkStringMapOperations ops);

void* hkStringMap_ctor_hkbProjectAssetManager(void* p) {
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(p, hkStringMapOperations());
    return p;
}
}   // namespace ns_hkStringMap_ctor_hkbProjectAssetManager_2

// @f4 0x141993430
namespace ns_hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141993430

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbProjectData *, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_ctor

// @f4 0x141993450
namespace ns_hkStringMap_hkbProjectData_hkContainerHeapAllocator_ctor {
class hkStringMapOperations
{
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* pThis, hkStringMapOperations operations);

void* hkStringMap_hkbProjectData_hkContainerHeapAllocator_ctor(void* pThis)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace ns_hkStringMap_hkbProjectData_hkContainerHeapAllocator_ctor

// @f4 0x1419934b0
namespace ns_hkPointerMap_dtor_hkbProjectAssetManager {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkbProjectAssetManager(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkbProjectAssetManager

// @f4 0x1419934e0
namespace ns_hkRefPtr_hkbAssetLoader_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbAssetLoader_dtor

// @f4 0x141993540
namespace ns_hkRefPtr_hkbScriptAssetLoader_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbScriptAssetLoader_dtor

// @f4 0x1419935a0
namespace ns_hkStorageStringMap_dtor_hkbProjectAssetManager {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_clear_hkbProjectAssetManager(void*);

void hkStorageStringMap_dtor_hkbProjectAssetManager(void* apArg1)
{
    hkStorageStringMap_clear_hkbProjectAssetManager(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_dtor_hkbProjectAssetManager

// @f4 0x1419935c0
namespace ns_hkStorageStringMap_dtor_hkbProjectAssetManager_2 {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_clear_hkbProjectAssetManager_2(void*);

void hkStorageStringMap_dtor_hkbProjectAssetManager_2(void* apArg1)
{
    hkStorageStringMap_clear_hkbProjectAssetManager_2(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_dtor_hkbProjectAssetManager_2

// @f4 0x1419935e0
namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_clear(void*);

void hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_clear(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_dtor

// @f4 0x141993600
namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_clear(void*);

void hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_clear(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_dtor

// @f4 0x141993660
namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141993660)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_dtor

// @f4 0x141993770
namespace ns_hkbProjectAssetManager_ProjectDependencies_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkbProjectAssetManager
{
    struct ProjectDependencies
    {
        ~ProjectDependencies();

        hkStringPtr* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
};

// src: PC_PDB_2019 0x141993770
hkbProjectAssetManager::ProjectDependencies::~ProjectDependencies()
{
    hkStringPtr* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkStringPtr();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(hkStringPtr));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkbProjectAssetManager_ProjectDependencies_dtor

// @f4 0x1419937f0
namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbProjectAssetManager_AnimationBindingSetInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_operator_new

// @f4 0x141993820
namespace ns_hkbProjectAssetManager_CharacterInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbProjectAssetManager_CharacterInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkbProjectAssetManager_CharacterInfo_operator_new

// @f4 0x141993850
namespace ns_hkbProjectAssetManager_ProjectDependencies_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkbProjectAssetManager_ProjectDependencies_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkbProjectAssetManager_ProjectDependencies_operator_new

// @f4 0x141993880
namespace ns_hkbCharacter_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbCharacter_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbCharacter_operator_new

// @f4 0x1419938b0
namespace ns_hkbScriptAssetLoader_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbScriptAssetLoader_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbScriptAssetLoader_operator_new

// @f4 0x1419938e0
namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_operator_delete {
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

void hkbProjectAssetManager_AnimationBindingSetInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_operator_delete

// @f4 0x141993920
namespace ns_hkbProjectAssetManager_CharacterInfo_operator_delete {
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

void hkbProjectAssetManager_CharacterInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbProjectAssetManager_CharacterInfo_operator_delete

// @f4 0x141993960
namespace ns_hkbProjectAssetManager_ProjectDependencies_operator_delete {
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

void hkbProjectAssetManager_ProjectDependencies_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkbProjectAssetManager_ProjectDependencies_operator_delete

// @f4 0x1419939a0
namespace ns_hkbProjectAssetManager_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbProjectAssetManager_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbProjectAssetManager_operator_delete

// @f4 0x141993a00
namespace ns_hkRefPtr_hkbAssetLoader_operator_assign {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141993a00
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
}   // namespace ns_hkRefPtr_hkbAssetLoader_operator_assign

// @f4 0x141993a90
namespace ns_hkRefPtr_hkbScriptAssetLoader_operator_assign {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141993a90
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
}   // namespace ns_hkRefPtr_hkbScriptAssetLoader_operator_assign

// @f4 0x141993b70
namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_scalar_deleting_dtor

// @f4 0x141993bf0
namespace ns_hkbProjectAssetManager_CharacterInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbProjectAssetManager_CharacterInfo_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkbProjectAssetManager_CharacterInfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkbProjectAssetManager_CharacterInfo_scalar_deleting_dtor

// @f4 0x141993c40
namespace ns_hkbProjectAssetManager_ProjectDependencies_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbProjectAssetManager_ProjectDependencies_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkbProjectAssetManager_ProjectDependencies_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkbProjectAssetManager_ProjectDependencies_scalar_deleting_dtor

// @f4 0x141993c90
namespace ns_hkbProjectAssetManager_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbProjectAssetManager_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbProjectAssetManager_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbProjectAssetManager_scalar_deleting_dtor

// @f4 0x141993d70
namespace ns_hkStorageStringMap_clear_hkbProjectAssetManager {
// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp

class Dummy;
namespace hkbProjectAssetManager { class CharacterInfo; }

struct hkStringMapOperations
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<hkbProjectAssetManager::CharacterInfo*,hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
}   // namespace ns_hkStorageStringMap_clear_hkbProjectAssetManager

// @f4 0x141993e00
namespace ns_hkStorageStringMap_clear_hkbProjectAssetManager_2 {
// src: PC_PDB_2019 0x141993e00

class hkBool {
public:
    bool m_value;
    hkBool(bool value) : m_value(value) {}
};

class Dummy {};
class hkMemoryAllocator {};
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename OPS, typename ALLOC>
struct hkCachedHashMap {
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    unsigned __int64 getKey(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    void clear();
};

namespace hkString {
    void strFree(char* str, hkMemoryAllocator& alloc);
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

extern "C" void hkStorageStringMap_clear_hkbProjectAssetManager_2(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map)
{
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* const table = map;
    Dummy* it = table->getIterator();
    while (true) {
        hkBool valid = table->isValid(it);
        if (!valid.m_value)
            break;
        hkString::strFree((char*)table->getKey(it), hkContainerHeapAllocator_s_alloc);
        it = table->getNext(it);
    }
    table->clear();
}
}   // namespace ns_hkStorageStringMap_clear_hkbProjectAssetManager_2

// @f4 0x141993e90
namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_clear {
// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp

class Dummy;
class hkbBehaviorGraph;

struct hkStringMapOperations
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<hkbBehaviorGraph*,hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
}   // namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_clear

// @f4 0x141993f20
namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_clear {
struct hkbProjectData;
struct hkContainerHeapAllocator;
struct hkMemoryAllocator;
struct Dummy;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkBool
{
    uint8_t value;
};

struct hkCachedHashMapBase
{
};

struct hkStorageStringMapBase
{
    uint8_t pad0[0x10];
};

void hkString_strFree_char_hkMemoryAllocator(char* str, hkMemoryAllocator& allocator);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_clear(hkCachedHashMapBase* map);
Dummy* hkCachedHashMap_getIterator_hkStringMap(const hkCachedHashMapBase* map);
char* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(const hkCachedHashMapBase* map, Dummy* iter);
Dummy* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(const hkCachedHashMapBase* map, Dummy* iter);
hkBool hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(const hkCachedHashMapBase* map, hkBool* result, Dummy* iter);

template <typename T, typename Allocator>
struct hkStorageStringMap : hkStorageStringMapBase
{
    void clear();
};

// src: PC_PDB_2019 0x141993f20
void hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::clear()
{
    hkCachedHashMapBase* map = (hkCachedHashMapBase*)this;
    Dummy* iter = hkCachedHashMap_getIterator_hkStringMap(map);
    {
        hkBool valid;
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, &valid, iter);
        while (valid.value != 0)
        {
            char* key = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(map, iter);
            hkString_strFree_char_hkMemoryAllocator(key, hkContainerHeapAllocator_s_alloc);
            iter = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(map, iter);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, &valid, iter);
        }
    }
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_clear(map);
}
}   // namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_clear
