// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142522500
namespace ns_BSPathBuilder_BuildDetailedPath {
class BSPathingSolution
{
public:
    void ClearCurrentDetailedPath();
    void SmoothHeights(const class BSPathingRequest* request);
    char m_unused00[0x88];
    uint32_t m_startIndex;
    uint32_t m_endIndex;
    char m_unused90[0x10];
    uint32_t m_nodeCount;
};

class IPathBuilderTracker {};
class NullPathBuilderTracker {};

class BSPathingRequest
{
public:
    IPathBuilderTracker& GetPathBuilderTracker() const;
    char m_unused00[0x3b];
    uint8_t m_flags3b;
    char m_unused3c[0x54];
    float m_distance;
    char m_unused94[0x2c];
    float m_curvature;
    char m_unusedc4[0x18];
    uint8_t m_flags;
};

class IPathBuilderTracker;
extern "C" IPathBuilderTracker* BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
extern "C" void IPathBuilderTracker_Error(IPathBuilderTracker* tracker, const char* text, int start, int end);
extern "C" bool BSPathing_AdjustPathStartTangent(void* pathing, BSPathingRequest* request, BSPathingSolution& solution);
extern "C" bool BSPathing_AdjustPathEndTangent(void* pathing, BSPathingRequest* request, BSPathingSolution& solution);
extern "C" bool BSPathing_ComputePathTangents(void* pathing, BSPathingSolution& solution, bool start, bool end);
extern "C" void BSPathBuilder_ApplyMeanderSettings(void* builder);
extern "C" const char string_2678[];
extern char bUseTangentSmoothingSC_uValue_str;
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

struct RequestRef
{
    BSPathingRequest* m_ptr;
    __forceinline BSPathingRequest* get() const { return m_ptr; }
};

class BSPathBuilder
{
public:
    char m_unused00[0x38];
    BSPathingRequest* m_request;
    BSPathingSolution* m_solution;

private:
    bool BuildDetailedPath(uint32_t index);
    bool FindLoadedNodeIndices(uint32_t index, int& start, int& end);
    bool BuildDetailedPathForLoadedVirtualNodes();
    bool ValidateCurvatureOrClearTangentAtNode(BSPathingSolution& solution, uint32_t node, float curvature);
};

// src: PC_PDB_2019 0x142522500
bool BSPathBuilder::BuildDetailedPath(uint32_t index)
{
    m_solution->ClearCurrentDetailedPath();
    int start = -1;
    int end = -1;
    if (!FindLoadedNodeIndices(index, start, end))
        return true;

    m_solution->m_startIndex = start;
    m_solution->m_endIndex = end;
    bool detailed = BuildDetailedPathForLoadedVirtualNodes();
    if (!detailed)
    {
        BSPathingSolution* solution = m_solution;
        IPathBuilderTracker* tracker = m_request ? &m_request->GetPathBuilderTracker() : BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
        IPathBuilderTracker_Error(tracker, string_2678, solution->m_startIndex, solution->m_endIndex);
        if (m_solution->m_nodeCount < 2)
            return false;
    }

    BSPathBuilder_ApplyMeanderSettings(this);
    if (m_request->m_flags & 8)
        m_solution->SmoothHeights(m_request);
    bool startTangent = BSPathing_AdjustPathStartTangent(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, m_request, *m_solution);
    bool endTangent = false;
    if (detailed)
        endTangent = BSPathing_AdjustPathEndTangent(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, m_request, *m_solution);

    if (bUseTangentSmoothingSC_uValue_str)
    {
        BSPathing_ComputePathTangents(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *m_solution, startTangent, endTangent);
        if (startTangent)
        {
            RequestRef ref = { m_request };
            if (!(ref.get()->m_flags3b & 8))
                ValidateCurvatureOrClearTangentAtNode(*m_solution, 0, ref.get()->m_curvature);
        }
        if (endTangent)
        {
            if (m_request->m_distance == 0.0f)
                ValidateCurvatureOrClearTangentAtNode(*m_solution, m_solution->m_nodeCount - 1, m_request->m_curvature);
        }
    }
    return detailed;
}
}   // namespace ns_BSPathBuilder_BuildDetailedPath
