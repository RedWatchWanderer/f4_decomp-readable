// Functions of bsanimation/AnimationStanceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1416b0b30
namespace ns_BSTDerivedCreator_Create_AnimationBoneTransform {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator&);
extern void BSTArrayBase_ctor(BSTArrayBase&);

template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(allocator);
        BSTArrayBase_ctor(elements);
    }
    ~BSTArray();
};
template<class K, class V> struct BSTTuple;
template<class T> class AnimationStanceFireLocationData;
template<class T> class AnimationStanceNodeLocationData;
struct AnimationBoneTransform;
class __declspec(novtable) IAnimationStanceData {
    unsigned refCount;
public:
    IAnimationStanceData() : refCount(0) {}
    virtual ~IAnimationStanceData();
};
template<class T> class AnimationStanceData : public IAnimationStanceData {
    BSTArray<BSTTuple<unsigned, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<unsigned, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
public:
    virtual ~AnimationStanceData();
};
template<class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};
template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};
typedef AnimationStanceData<AnimationBoneTransform> BoneStanceData;
template<>
// src: PC_PDB_2019 0x1416b0b30
IAnimationStanceData* BSTDerivedCreator<BoneStanceData, IAnimationStanceData>::Create() const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BoneStanceData), 0, false);
    return new (storage) BoneStanceData;
}
}   // namespace ns_BSTDerivedCreator_Create_AnimationBoneTransform
