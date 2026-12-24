// Functions of shared/tesforms/objects/TESObjectWEAP in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include "NiRefObject.h"

// @f4 0x140356380
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSConnectPoint_ForEachParent_lambda_29ed50ab {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiObjectNET {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class NiAVObject : public NiObjectNET {};

template<class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* apCurrent) : current(apCurrent) {}
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
private:
    const T* current;
};

template<class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    const_iterator begin() const {
        const T* result = 0;
        if (size) result = static_cast<const T*>(QBuffer());
        return const_iterator(result);
    }
    const_iterator end() const {
        const T* result = 0;
        if (size) result = static_cast<const T*>(QBuffer()) + size;
        return const_iterator(result);
    }

    template<class Func>
    int ForEach(const Func& functor) const {
        for (const T& item : *this) {
            int result = functor(item);
            if (result != 1) {
                return result;
            }
        }
        return 1;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSConnectPoint {
    class Parent;
    typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;

    class Parents : public NiExtraData {
    public:
        BSTArray<ParentPtr> parents;
    };

    template<class Func>
    bool ForEachParent(NiAVObject* apObject, const Func& arFunc);
}

class ParentVisitor;
extern int lambda_29ed50ab_operator_call(const ParentVisitor* visitor, const BSConnectPoint::ParentPtr& parent);

class ParentVisitor {
public:
    int operator()(const BSConnectPoint::ParentPtr& parent) const { return lambda_29ed50ab_operator_call(this, parent); }
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
};

extern BSFixedString BSConnectPoint_Parents_TagS;

// src: PC_PDB_2019 0x140356380
template<>
bool BSConnectPoint::ForEachParent<ParentVisitor>(NiAVObject* apObject, const ParentVisitor& arFunc)
{
    bool found = false;
    const Parents* parents = apObject ? static_cast<Parents*>(apObject->GetExtraData(BSConnectPoint_Parents_TagS)) : 0;
    if (parents) {
        ParentVisitor func = arFunc;
        parents->parents.ForEach(func);
        found = true;
    }
    return found;
}

}   // namespace ns_BSConnectPoint_ForEachParent_lambda_29ed50ab
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
