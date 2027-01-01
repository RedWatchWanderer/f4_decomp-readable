// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"
#include <intrin.h>
#include "shared/ReferenceHandle.h"

// @f4 0x1405e3b80  shared/tesforms/character/TESQuest.cpp:4124
// src: modding community
struct BSHandleRefObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long refCount;
};

// src: modding community
struct TESObjectREFR {
    void* formVtable;
    uint64_t SourceFiles;
    void* formEditorData;
    void* formData;
    BSHandleRefObject handleRefObject;
};

// src: modding community
template <class T>
struct NiPointer {
    NiPointer() : m_pObject(nullptr) {}

    void Release()
    {
        if (m_pObject) {
            BSHandleRefObject& handle = m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&handle.refCount) & 0x3FF) == 0) {
                handle.DeleteThis();
            }
        }
    }

    T* m_pObject;
};

// src: reasoned names from the reference comparison
struct ReferenceComparisonEntry {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    ReferenceHandle referenceHandle;
};

struct ReferenceComparisonContext {
    TESObjectREFR* origin;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle& handle, NiPointer<TESObjectREFR>& reference);
__declspec(noalias) float TESObjectREFR_GetDistanceFromReference(TESObjectREFR* reference, TESObjectREFR* origin, bool useCenter, bool ignoreHeight);

// src: reasoned name from comparing the results for two references
int CompareReferenceDistances(const ReferenceComparisonContext& context,
    const ReferenceComparisonEntry& first, const ReferenceComparisonEntry& second)
{
    ReferenceHandle firstHandle = first.referenceHandle;
    NiPointer<TESObjectREFR> spref1;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(firstHandle, spref1);

    const float unavailable = FLT_MAX;
    float firstDistance = spref1.m_pObject
        ? TESObjectREFR_GetDistanceFromReference(spref1.m_pObject, context.origin, false, false)
        : unavailable;

    ReferenceHandle secondHandle = second.referenceHandle;
    NiPointer<TESObjectREFR> spref2;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(secondHandle, spref2);

    float secondDistance = spref2.m_pObject
        ? TESObjectREFR_GetDistanceFromReference(spref2.m_pObject, context.origin, false, false)
        : unavailable;

    int result = 0;
    if (firstDistance != secondDistance) {
        if (firstDistance == unavailable) {
            result = 1;
        } else if (secondDistance == unavailable) {
            result = -1;
        } else {
            result = static_cast<int>(firstDistance - secondDistance);
        }
    }

    spref2.Release();
    spref1.Release();
    return result;
}
