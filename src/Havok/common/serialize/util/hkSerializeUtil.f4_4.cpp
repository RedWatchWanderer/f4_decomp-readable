// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141503830
namespace ns_hkDefaultClassWrapper_dtor {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A counted Havok pointer.  src: modding community (hkRefPtr)
template <class T>
struct hkRefPtr {
    ~hkRefPtr() {
        if (pointer) {
            pointer->removeReference();
        }
        pointer = 0;
    }

    T* pointer;
};

struct __declspec(novtable) ShapeHolder : hkBaseObject {
    ~ShapeHolder();

    uint64_t unk08;
    hkRefPtr<hkReferencedObject> shape;
};

ShapeHolder::~ShapeHolder() {
}
}   // namespace ns_hkDefaultClassWrapper_dtor
