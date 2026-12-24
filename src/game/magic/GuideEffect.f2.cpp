// Functions of game/magic/GuideEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140c5da70
namespace ns_lambda_536608b6_operator_call {
// src: TeleportPath::ComputeLength and TESQuestTarget::REF_DATA::GetTrackingRef
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {};
template<class T, class Base> class BSPointerHandle {
public:
    unsigned id;
    BSPointerHandle() : id(0) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > TrackingHandle;
class TESQuestTarget {
public:
    struct REF_DATA { TrackingHandle GetTrackingRef() const; };
};
class TeleportPath : public TESQuestTarget::REF_DATA {
public:
    float ComputeLength();
};
struct PathChoice {
    void* origin;
    void* destination;
    TrackingHandle tracking;
    float length;
};
struct ShortestPathVisitor {
    PathChoice& best;
    void* const& origin;
    void* const& destination;
    unsigned lambda_536608b6_operator_call(TeleportPath& path);
};
unsigned ShortestPathVisitor::lambda_536608b6_operator_call(TeleportPath& path) {
    float length = path.ComputeLength();
    if (length < best.length) {
        best.origin = origin;
        best.destination = destination;
        best.tracking = path.GetTrackingRef();
        best.length = length;
    }
    return 1;
}
}   // namespace ns_lambda_536608b6_operator_call

// @f4 0x140c5dfb0
namespace ns_BSTArray_ForEach_lambda_536608b6 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct REF_DATA;

struct Handle {
    uint32_t uiHandle;
};

struct BestTarget {
    void* pField00;
    void* pField08;
    Handle kHandle;
    float fBestLength;
};

struct TargetFunctor {
    BestTarget* pBest;
    void** ppField08;
    void** ppField10;
};

float TeleportPath_ComputeLength(REF_DATA* apRefData);
Handle* TESQuestTarget_REF_DATA_GetTrackingRef(const REF_DATA* apRefData, Handle* apOut);

struct RefDataArray {
    REF_DATA** pData;
    uint32_t uiAlloc;
    uint32_t uiPad0C;
    uint32_t uiSize;

    REF_DATA* const* begin() const { return !uiSize ? 0 : pData; }
    REF_DATA* const* end() const { return !uiSize ? 0 : pData + uiSize; }
};

BSContainer::ForEachResult BSTArray_ForEach_lambda_536608b6(const RefDataArray* apArray, const TargetFunctor& arFunctor)
{
    REF_DATA* const* pIt = apArray->begin();
    REF_DATA* const* pEnd = apArray->end();
    for (; pIt != pEnd; ++pIt) {
        REF_DATA* pRefData = *pIt;
        float fLength = TeleportPath_ComputeLength(pRefData);
        if (fLength < arFunctor.pBest->fBestLength) {
            arFunctor.pBest->pField00 = *arFunctor.ppField08;
            arFunctor.pBest->pField08 = *arFunctor.ppField10;
            Handle kTemp;
            arFunctor.pBest->kHandle = *TESQuestTarget_REF_DATA_GetTrackingRef(pRefData, &kTemp);
            arFunctor.pBest->fBestLength = fLength;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_536608b6
