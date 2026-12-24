// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include <math.h>

// @f4 0x142491570
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_AdjustPathStartTangent {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSPathingStart {
public:
    BSPathingLocation Location;
    float fHeading;
    bool HasHeading() const { return (Location.uiClientData & 3) == 1; }
};

class BSPathingRequest {
public:
    void* requestState[2];
    BSPathingStart Start;
    unsigned char Goal[0x50];
    unsigned char Restrictions[0x18];
    unsigned char SearchParameters[0x10];
    struct {
        float fRadius;
        unsigned char movement[0x1c];
    } ActorAttributes;
    unsigned char ActorAvoidanceParameters[0x20];
    void* spDefaultParameters;
    unsigned char MeanderSettings[0x18];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;

    const BSPathingStart& GetOptionalStart(unsigned i) const {
        return static_cast<const BSPathingStart*>(OptionalStartArray.QBuffer())[i];
    }
};

class BSPathingNode {
public:
    BSPathingLocation Location;
    void* spActionAtNode;
    NiPoint3 Tangent;
};

class BSPathingSolution {
public:
    unsigned refCount;
    struct { unsigned capacity; union { void* heap; unsigned char nodes[0x70]; }; unsigned count; } VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;

    BSPathingNode* GetNode(unsigned i) {
        return static_cast<BSPathingNode*>(CurrentPathingNodes.QBuffer()) + i;
    }
};

class BSPathing {
public:
    NiPoint3 ComputeInitialTangentForActor(float afHeading, const BSPathingLocation& aLocation,
                                          const BSPathingLocation& aNextLocation, float afRadius);
    bool AdjustPathStartTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath);
};
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// src: PC_PDB_2019 0x142491570
bool BSPathing::AdjustPathStartTangent(const BSPathingRequest& arRequest, BSPathingSolution& arPath) {
    bool adjusted = false;
    bool hasHeading = arRequest.Start.HasHeading();
    float heading = arRequest.Start.fHeading;
    if (!arPath.iFirstLoadedVirtualNodeIndex && arPath.CurrentPathingNodes.size >= 2) {
        for (unsigned i = 0; i < arRequest.OptionalStartArray.size; ++i) {
            const BSPathingStart& start = arRequest.GetOptionalStart(i);
            const NiPoint3& pos = arPath.GetNode(0)->Location.Location;
            if (fabsf(pos.x - start.Location.Location.x) < 1.0f &&
                fabsf(pos.y - start.Location.Location.y) < 1.0f) {
                hasHeading = arRequest.GetOptionalStart(i).HasHeading();
                heading = arRequest.GetOptionalStart(i).fHeading;
            }
        }

        if (hasHeading) {
            BSPathingNode* first = arPath.GetNode(0);
            BSPathingNode* next = arPath.GetNode(1);
            if (first && next) {
                NiPoint3 delta = next->Location.Location - first->Location.Location;
                if (delta.Dot(delta) > 4096.0f) {
                    first->Tangent = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->ComputeInitialTangentForActor(
                        heading, first->Location, next->Location, arRequest.ActorAttributes.fRadius);
                    adjusted = true;
                }
            }
        }
    }
    return adjusted;
}
}   // namespace ns_BSPathing_AdjustPathStartTangent
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
