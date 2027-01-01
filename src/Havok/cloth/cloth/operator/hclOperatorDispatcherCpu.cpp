// Functions of Havok/cloth/cloth/operator/hclOperatorDispatcherCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "enums/hclOperatorType.h"

// @f4 0x141dd9500  Havok/cloth/cloth/operator/hclOperatorDispatcherCpu.cpp:51
struct ClothBuffer { char bufferData[0x100]; int m_currentShadowIndex; };
struct TransformSet;
struct ClothSimulation;
struct ClothInstance {
    char instanceData[0x20];
    ClothSimulation** m_simClothInstances_m_data;
    char simulationCapacity[8];
    ClothBuffer** m_buffers_m_data;
    char bufferCapacity[8];
    TransformSet** m_transformSets_m_data;
    ClothBuffer* Active(int index) const { return m_buffers_m_data[m_buffers_m_data[index]->m_currentShadowIndex]; }
};
struct hclOperatorExecutionData { float m_timeStep; void* m_world; ClothInstance* m_clothInstance; };
struct OperatorResult { OperatorResult(); int m_enum; };
struct hclOperator {
    const void* dispatch;
    char objectData[0x10];
    int m_type;
    OperatorResult hclSimulateOperator_executeCpu(ClothInstance*, float timeStep);
    OperatorResult hclCopyVerticesOperator_executeCpu(ClothBuffer* source, ClothBuffer* destination);
};
struct BufferPair { int first, second; };
struct BasicOperator : hclOperator { BufferPair buffers; };
struct IndexedOperator : hclOperator { char parameters[0x10]; BufferPair buffers; int third; };
struct BlendOperator : hclOperator { char parameters[0x30]; BufferPair buffers; };
struct DeformOperator : hclOperator { char parameters[0x20]; BufferPair buffers; };
struct SkinOperator : hclOperator {
    char skinData[0x44];
    int source, destination, transformSet;
    char mappingData[5];
    bool useNormals;
};
struct GatherOperator : hclOperator { char selection[0x60]; int buffer; };
struct ScatterOperator : hclOperator { char selection[0x90]; int buffer; };
struct ErrorStream { char streamData[0x20]; };
void hkErrStream_ctor(ErrorStream*, char* buffer, int size);
void hkOstream_operator_shl_char_2(ErrorStream*, const char* message);
int hkError_messageError(unsigned id, const char* message, const char* file, int line);
void hkErrStream_dtor(ErrorStream*);

void hclGatherSomeVerticesOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclGatherAllVerticesOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclMeshMeshDeformOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPNOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPNTBOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPNOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPNTOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPNTBOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclSkinOperator_executeCpu_dual(hclOperator*, ClothBuffer*, TransformSet*, ClothBuffer*, void*);
void hclSkinOperator_executeCpu_linear(hclOperator*, ClothBuffer*, TransformSet*, ClothBuffer*, void*);
void hclBoneSpaceSkinPOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclBoneSpaceSkinPNOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclBoneSpaceSkinPNTOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclBoneSpaceSkinPNTBOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPNOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPNTOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPNTBOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclBlendSomeVerticesOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*, ClothBuffer*);
void hclMoveParticlesOperator_executeCpu(hclOperator*, ClothSimulation*, ClothBuffer*);
void hclInputConvertOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclOutputConvertOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclUpdateAllVertexFramesOperator_executeCpu(hclOperator*, ClothBuffer*);
void hclUpdateSomeVertexFramesOperator_executeCpu(hclOperator*, ClothBuffer*);
void hclMeshBoneDeformOperator_executeCpu(hclOperator*, ClothBuffer*, TransformSet*);
void hclSimpleMeshBoneDeformOperator_executeCpu(hclOperator*, ClothBuffer*, TransformSet*);

void hclOperatorDispatcher_dispatchCpu(hclOperator* op, const hclOperatorExecutionData* executionData)
{
    ClothInstance* instance = executionData->m_clothInstance;
    switch (op->m_type) {
    case HCL_OPERATOR_SIMULATE: {
        op->hclSimulateOperator_executeCpu(instance, executionData->m_timeStep);
        return;
    }
    case HCL_OPERATOR_GATHER_SOME_VERTICES: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclGatherSomeVerticesOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case HCL_OPERATOR_GATHER_ALL_VERTICES: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclGatherAllVerticesOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case HCL_OPERATOR_COPY_VERTICES: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        op->hclCopyVerticesOperator_executeCpu(instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case HCL_OPERATOR_MESH_MESH_DEFORM: {
        const BufferPair& indices = static_cast<BlendOperator*>(op)->buffers;
        hclMeshMeshDeformOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_P:
    case HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PN:
    case HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PNT:
    case HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PNTB: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        ClothBuffer* first = instance->Active(indices.first);
        ClothBuffer* second = instance->Active(indices.second);
        switch (op->m_type) {
        case HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_P:
            hclBoneSpaceMeshMeshDeformPOperator_executeCpu(op, first, second);
            break;
        case HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PN:
            hclBoneSpaceMeshMeshDeformPNOperator_executeCpu(op, first, second);
            break;
        case HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PNT:
            hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu(op, first, second);
            break;
        case HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PNTB:
            hclBoneSpaceMeshMeshDeformPNTBOperator_executeCpu(op, first, second);
            break;
        }
        return;
    }
    case HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_P:
    case HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_PN:
    case HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_PNT:
    case HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_PNTB: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        ClothBuffer* first = instance->Active(indices.first);
        ClothBuffer* second = instance->Active(indices.second);
        switch (op->m_type) {
        case HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_P:
            hclObjectSpaceMeshMeshDeformPOperator_executeCpu(op, first, second);
            break;
        case HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_PN:
            hclObjectSpaceMeshMeshDeformPNOperator_executeCpu(op, first, second);
            break;
        case HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_PNT:
            hclObjectSpaceMeshMeshDeformPNTOperator_executeCpu(op, first, second);
            break;
        case HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_PNTB:
            hclObjectSpaceMeshMeshDeformPNTBOperator_executeCpu(op, first, second);
            break;
        }
        return;
    }
    case HCL_OPERATOR_SKIN: {
        SkinOperator* skin = static_cast<SkinOperator*>(op);
        ClothBuffer* first = instance->Active(skin->source);
        ClothBuffer* second = instance->Active(skin->destination);
        TransformSet* transforms = instance->m_transformSets_m_data[skin->transformSet];
        if (skin->useNormals)
            hclSkinOperator_executeCpu_dual(op, first, transforms, second, executionData->m_world);
        else
            hclSkinOperator_executeCpu_linear(op, first, transforms, second, executionData->m_world);
        return;
    }
    case HCL_OPERATOR_BONESPACE_SKIN_P:
    case HCL_OPERATOR_BONESPACE_SKIN_PN:
    case HCL_OPERATOR_BONESPACE_SKIN_PNT:
    case HCL_OPERATOR_BONESPACE_SKIN_PNTB: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        ClothBuffer* second = instance->Active(indices.first);
        TransformSet* transforms = instance->m_transformSets_m_data[indices.second];
        switch (op->m_type) {
        case HCL_OPERATOR_BONESPACE_SKIN_P:
            hclBoneSpaceSkinPOperator_executeCpu(op, transforms, second);
            break;
        case HCL_OPERATOR_BONESPACE_SKIN_PN:
            hclBoneSpaceSkinPNOperator_executeCpu(op, transforms, second);
            break;
        case HCL_OPERATOR_BONESPACE_SKIN_PNT:
            hclBoneSpaceSkinPNTOperator_executeCpu(op, transforms, second);
            break;
        case HCL_OPERATOR_BONESPACE_SKIN_PNTB:
            hclBoneSpaceSkinPNTBOperator_executeCpu(op, transforms, second);
            break;
        }
        return;
    }
    case HCL_OPERATOR_OBJECTSPACE_SKIN_P:
    case HCL_OPERATOR_OBJECTSPACE_SKIN_PN:
    case HCL_OPERATOR_OBJECTSPACE_SKIN_PNT:
    case HCL_OPERATOR_OBJECTSPACE_SKIN_PNTB: {
        const BufferPair& indices = static_cast<DeformOperator*>(op)->buffers;
        ClothBuffer* second = instance->Active(indices.first);
        TransformSet* transforms = instance->m_transformSets_m_data[indices.second];
        switch (op->m_type) {
        case HCL_OPERATOR_OBJECTSPACE_SKIN_P:
            hclObjectSpaceSkinPOperator_executeCpu(op, transforms, second);
            break;
        case HCL_OPERATOR_OBJECTSPACE_SKIN_PN:
            hclObjectSpaceSkinPNOperator_executeCpu(op, transforms, second);
            break;
        case HCL_OPERATOR_OBJECTSPACE_SKIN_PNT:
            hclObjectSpaceSkinPNTOperator_executeCpu(op, transforms, second);
            break;
        case HCL_OPERATOR_OBJECTSPACE_SKIN_PNTB:
            hclObjectSpaceSkinPNTBOperator_executeCpu(op, transforms, second);
            break;
        }
        return;
    }
    case HCL_OPERATOR_BLEND_SOME_VERTICES: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclBlendSomeVerticesOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second), instance->Active(static_cast<IndexedOperator*>(op)->third));
        return;
    }
    case HCL_OPERATOR_MOVE_SOME_PARTICLES: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclMoveParticlesOperator_executeCpu(op, instance->m_simClothInstances_m_data[indices.first], instance->Active(indices.second));
        return;
    }
    case HCL_OPERATOR_CONVERT_INPUT: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclInputConvertOperator_executeCpu(op, instance->m_buffers_m_data[indices.first], instance->m_buffers_m_data[indices.second]);
        return;
    }
    case HCL_OPERATOR_CONVERT_OUTPUT: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclOutputConvertOperator_executeCpu(op, instance->m_buffers_m_data[indices.second], instance->m_buffers_m_data[indices.first]);
        return;
    }
    case HCL_OPERATOR_UPDATE_ALL_VERTEX_FRAMES: {
        hclUpdateAllVertexFramesOperator_executeCpu(op, instance->Active(static_cast<GatherOperator*>(op)->buffer));
        return;
    }
    case HCL_OPERATOR_UPDATE_SOME_VERTEX_FRAMES: {
        hclUpdateSomeVertexFramesOperator_executeCpu(op, instance->Active(static_cast<ScatterOperator*>(op)->buffer));
        return;
    }
    case HCL_OPERATOR_MESH_BONE_DEFORM: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclMeshBoneDeformOperator_executeCpu(op, instance->Active(indices.first), instance->m_transformSets_m_data[indices.second]);
        return;
    }
    case HCL_OPERATOR_SIMPLE_MESH_BONE_DEFORM: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclSimpleMeshBoneDeformOperator_executeCpu(op, instance->Active(indices.first), instance->m_transformSets_m_data[indices.second]);
        return;
    }
    default: {
        char assertBuf[512];
        ErrorStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, sizeof(assertBuf));
        hkOstream_operator_shl_char_2(&ostr, "Unknown operator");
        if (hkError_messageError(0x20238843, assertBuf, "Operator\\hclOperatorDispatcherCpu.cpp", 346))
            __debugbreak();
        hkErrStream_dtor(&ostr);
    }
    }
}
