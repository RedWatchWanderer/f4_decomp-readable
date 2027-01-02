// Functions of shared/tesforms/objects/BGSNavmeshableObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <string.h>

// @f4 0x1402f7880  shared/tesforms/objects/BGSNavmeshableObject.cpp:22
struct Component {
    void* spEmbeddedNavmesh;
};

struct Form {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0xad];
    Component componentC8;
    uint8_t unk0D0[0x50];
    Component component120;
};

// The component for form types 0x1B, 0x24 and 0x2A, nothing for the others.
Component* BGSNavmeshableObject_GetAsNavmeshableObject(Form* apBoundObject)
{
    int type = apBoundObject->formType;
    switch (type) {
    case 0x1B:
    case 0x2A:
        return &apBoundObject->component120;
    case 0x24:
        return &apBoundObject->componentC8;
    default:
        return nullptr;
    }
}

// @f4 0x1402f78b0  shared/tesforms/objects/BGSNavmeshableObject.cpp:45
namespace ns_BGSNavmeshableObject_SetEmbeddedNavmesh {
struct NavMesh {
    virtual ~NavMesh();
    uintptr_t reserved08;
    uintptr_t reserved10;
    uintptr_t reserved18;
    uintptr_t reserved20;
    uintptr_t reserved28;
    volatile long uiRefCount;
};

struct ObjectRef {
    NavMesh* object;
    void BGSNavmeshableObject_SetEmbeddedNavmesh(const ObjectRef& source);
};

void ObjectRef::BGSNavmeshableObject_SetEmbeddedNavmesh(const ObjectRef& arspNavmesh)
{
    NavMesh* incoming = arspNavmesh.object;
    NavMesh* previous = object;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->uiRefCount);
        object = incoming;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
            delete previous;
    }
}
}   // namespace ns_BGSNavmeshableObject_SetEmbeddedNavmesh

// @f4 0x1402f78f0  shared/tesforms/objects/BGSNavmeshableObject.cpp:52
struct RefCounted
{
    virtual ~RefCounted();
    uint8_t unknown008[0x28];
    long uiRefCount;
};

void BGSNavmeshableObject_GetEmbeddedNavmesh(RefCounted** target, RefCounted** arspOutNavmesh)
{
    RefCounted* current = *target;
    RefCounted* other = *arspOutNavmesh;
    if (current == other)
        return;
    if (current != NULL)
        _InterlockedIncrement(&current->uiRefCount);
    *arspOutNavmesh = current;
    if (other != NULL)
    {
        if (_InterlockedDecrement(&other->uiRefCount) == 0)
            delete other;
    }
}

// @f4 0x1402f7930  shared/tesforms/objects/BGSNavmeshableObject.cpp:59
// BGSNavmeshableObject_HasEmbeddedNavmesh: null test of the first pointer in a block (src: reasoned from cmp [rcx],rax / setne al).
bool BGSNavmeshableObject_HasEmbeddedNavmesh(void* const* block)
{
    return block[0] != NULL;
}

// @f4 0x1402f7a90  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign_BGSNavmeshableObject {
struct NavMesh
{
    virtual ~NavMesh();

    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long uiRefCount;
};

struct BSTSmartPointer_NavMesh
{
    NavMesh* pPtr;
};

BSTSmartPointer_NavMesh* BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign_BGSNavmeshableObject(BSTSmartPointer_NavMesh* handle, NavMesh** aRhs)
{
    NavMesh* incoming = *aRhs;
    NavMesh* ptmp = handle->pPtr;

    if (incoming != ptmp)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->uiRefCount);

        handle->pPtr = incoming;

        if (ptmp != 0 && _InterlockedDecrement(&ptmp->uiRefCount) == 0)
            delete ptmp;
    }

    return handle;
}
}   // namespace ns_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign_BGSNavmeshableObject
