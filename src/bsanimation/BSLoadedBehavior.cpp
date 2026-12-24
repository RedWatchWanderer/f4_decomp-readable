// Functions of bsanimation/BSLoadedBehavior in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141884360
namespace ns_LoadedBehavior_ctor_BSLoadedBehavior {
struct Pointer {
    void* ptr;
};

Pointer* LoadedBehavior_ctor_BSLoadedBehavior(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_LoadedBehavior_ctor_BSLoadedBehavior

// @f4 0x141884380
namespace ns_LoadedBehavior_ctor_hkbBehaviorGraph {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: stores it, then takes a reference)
LocalHkRefPtr::LocalHkRefPtr(hkReferencedObject* pointer) : object(pointer)
{
    if (pointer)
        pointer->addReference();
}
}   // namespace ns_LoadedBehavior_ctor_hkbBehaviorGraph

// @f4 0x1418843d0
namespace ns_LoadedBehavior_ctor_BSLoadedBehavior_2 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(const LocalHkRefPtr& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: copies the pointer, then takes a reference)
LocalHkRefPtr::LocalHkRefPtr(const LocalHkRefPtr& other) : object(other.object)
{
    if (other.object)
        other.object->addReference();
}
}   // namespace ns_LoadedBehavior_ctor_BSLoadedBehavior_2

// @f4 0x141884410
namespace ns_BSTSmartPointer_hkbBehaviorGraph_BSTSmartPointerHavokRefCount_ctor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: stores it, then takes a reference)
LocalHkRefPtr::LocalHkRefPtr(hkReferencedObject* pointer) : object(pointer)
{
    if (pointer)
        pointer->addReference();
}
}   // namespace ns_BSTSmartPointer_hkbBehaviorGraph_BSTSmartPointerHavokRefCount_ctor
