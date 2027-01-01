// Functions of shared/facegen/BSFaceGenMorph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <DirectXMath.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/OwnerStandIn.h"
#include "types/FffTriMorphS.h"
#include "types/WrinkleWeightData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x1406821f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenMorph_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenMorph_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* value) {
    if (value->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, value->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BSFaceGenMorph_lambda_3917b636_operator_call

// @f4 0x140682240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenMorph_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenMorph_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BSFaceGenMorph_lambda_4b841932_operator_call

// @f4 0x1406826b0  shared/facegen/BSFaceGenMorph.cpp:33
namespace ns_ApplyStatisticalMorphToGeometry {
class CompactingStore
{
public:
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();
        uint64_t unk00;
        uint64_t unk08;
    };
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 out;
        out.x = x - rhs.x;
        out.y = y - rhs.y;
        out.z = z - rhs.z;
        return out;
    }

    NiPoint3 operator*(float s) const
    {
        NiPoint3 out;
        out.x = x * s;
        out.y = y * s;
        out.z = z * s;
        return out;
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

template <typename T>
struct CSArray
{
    T* pBuffer;
    uint64_t capacity;
    uint32_t iSize;

    const T* Data() const
    {
        return iSize ? pBuffer : 0;
    }
};


struct FffTriStatMorphS : FffTriMorphS
{
    unsigned int firstVtxOffset;
    unsigned int pad14;
    CSArray<unsigned int> vtxIdxList;
};

namespace
{
// src: PC_PDB_2019 0x1406826b0
void ApplyStatisticalMorphToGeometry(
    const FffTriStatMorphS* apMorph,
    float afModifierValue,
    NiPoint3* apVerts,
    NiPoint3* apMorphVerts)
{
    CompactingStore::Accessor whichMeshAccess;
    const unsigned int* pwhichMeshVerts = apMorph->vtxIdxList.Data();
    unsigned int uiFirst = apMorph->firstVtxOffset;
    for (unsigned int ivert = 0; ivert < apMorph->vtxIdxList.iSize; ++ivert)
    {
        unsigned int uiIdx = pwhichMeshVerts[ivert];
        apVerts[uiIdx] += (apMorphVerts[ivert + uiFirst] - apMorphVerts[uiIdx]) * afModifierValue;
    }
}
}
}   // namespace ns_ApplyStatisticalMorphToGeometry

// @f4 0x1406827a0  shared/facegen/BSFaceGenMorph.cpp:50
struct MorphPoint {
  float v[3];
  MorphPoint operator-(const MorphPoint &other) const {
    MorphPoint r = {{v[0] - other.v[0], v[1] - other.v[1], v[2] - other.v[2]}};
    return r;
  }
  MorphPoint operator*(float weight) const {
    MorphPoint r = {{v[0] * weight, v[1] * weight, v[2] * weight}};
    return r;
  }
  MorphPoint &operator+=(const MorphPoint &delta) {
    for (int i = 0; i < 3; ++i)
      v[i] += delta.v[i];
    return *this;
  }
};
struct MorphIndexArray : BSTArrayHeapAllocator, BSTArrayBase {
  const unsigned *begin() const {
    return size ? static_cast<const unsigned *>(data) : 0;
  }
};
struct HeadMorph {
  void *dispatch;
  unsigned references, flags, first;
  MorphIndexArray indices;
};
struct MorphAccess {
  void *pStoreBlock;
  void *pAddress;
};
extern void CompactingStore_Accessor_ctor(MorphAccess *);
extern void CompactingStore_Accessor_dtor(MorphAccess *);
void ApplyStatisticalMorphToBase(const HeadMorph *morph, float weight, MorphPoint *points,
                   unsigned count) {
  if (weight >= -1.0f && !(weight > 1.0f)) {
    MorphAccess access;
    CompactingStore_Accessor_ctor(&access);
    const unsigned *pwhichMeshVerts = morph->indices.begin();
    unsigned uifirstIndex = morph->first;
    for (unsigned i = 0; i < count; ++i) {
      MorphPoint &point = points[pwhichMeshVerts[i]];
      const MorphPoint &source = points[uifirstIndex + i];
      MorphPoint delta = source - point;
      delta = delta * weight;
      point += delta;
    }
    CompactingStore_Accessor_dtor(&access);
  }
}

// @f4 0x140682f50  shared/facegen/BSFaceGenMorph.cpp:176
namespace ns_ApplyWrinkleWeightsToGeometry {

namespace
{

// src: PC_PDB_2019 0x140682f50
void ApplyWrinkleWeightsToGeometry(const WrinkleWeightData* apWrinkleData, float afModifierValue, float* apWeights, unsigned int auiNumVerts)
{
    unsigned int uistart = apWrinkleData->uiStartVertex;
    unsigned int uiend = uistart + apWrinkleData->uiNumVerts;
    DirectX::XMVECTOR vOne = DirectX::g_XMOne;
    float* pfDst = apWeights + uistart;
    const float* pfSrc = apWrinkleData->pfData;
    DirectX::XMVECTOR afModifierValueVector = DirectX::XMVectorReplicate(afModifierValue);

    unsigned int numberDivBy4 = (uiend - uistart) >> 2;
    for (unsigned int i = 0; i < numberDivBy4; ++i)
    {
        DirectX::XMVECTOR vec2 = _mm_loadu_ps(pfSrc + i * 4);
        DirectX::XMVECTOR vec1 = _mm_loadu_ps(pfDst + i * 4);
        DirectX::XMVECTOR vScaled = DirectX::XMVectorMultiply(vec2, afModifierValueVector);
        DirectX::XMVECTOR vMax = DirectX::XMVectorMax(vec1, vScaled);
        DirectX::XMVECTOR vClamped = DirectX::XMVectorMin(vMax, vOne);
        _mm_storeu_ps(pfDst + i * 4, vClamped);
    }

    unsigned int uiSrcIndex = numberDivBy4 << 2;
    unsigned int uiVertIndex = uistart + uiSrcIndex;
    for (; uiVertIndex < uiend; ++uiVertIndex, ++uiSrcIndex)
    {
        // Q14: the clamp as max then min of the stored weight (read again for the max, as an inline max/min expands):
        // a separate weight local swaps the xmm1/xmm2 roles in the unrolled tail (19 rows)
        const float fScaled = afModifierValue * apWrinkleData->pfData[uiSrcIndex];
        const float fMax = (apWeights[uiVertIndex] > fScaled) ? apWeights[uiVertIndex] : fScaled;
        apWeights[uiVertIndex] = (fMax > 1.0f) ? 1.0f : fMax;
    }
}

}
}   // namespace ns_ApplyWrinkleWeightsToGeometry
