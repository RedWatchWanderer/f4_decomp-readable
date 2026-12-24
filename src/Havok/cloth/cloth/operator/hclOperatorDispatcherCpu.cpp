// Functions of Havok/cloth/cloth/operator/hclOperatorDispatcherCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141dd9500
namespace ns_hclOperatorDispatcher_dispatchCpu {
struct ClothBuffer { char bufferData[0x100]; int activeIndex; };
struct TransformSet;
struct ClothSimulation;
struct ClothInstance {
    char instanceData[0x20];
    ClothSimulation** simulations;
    char simulationCapacity[8];
    ClothBuffer** buffers;
    char bufferCapacity[8];
    TransformSet** transforms;
    ClothBuffer* Active(int index) const { return buffers[buffers[index]->activeIndex]; }
};
struct StepInput { float timeStep; void* scratch; ClothInstance* instance; };
struct OperatorResult { OperatorResult(); int status; };
struct Operator {
    const void* dispatch;
    char objectData[0x10];
    int type;
    OperatorResult hclSimulateOperator_executeCpu(ClothInstance*, float timeStep);
    OperatorResult hclCopyVerticesOperator_executeCpu(ClothBuffer* source, ClothBuffer* destination);
};
struct BufferPair { int first, second; };
struct BasicOperator : Operator { BufferPair buffers; };
struct IndexedOperator : Operator { char parameters[0x10]; BufferPair buffers; int third; };
struct BlendOperator : Operator { char parameters[0x30]; BufferPair buffers; };
struct DeformOperator : Operator { char parameters[0x20]; BufferPair buffers; };
struct SkinOperator : Operator {
    char skinData[0x44];
    int source, destination, transformSet;
    char mappingData[5];
    bool useNormals;
};
struct GatherOperator : Operator { char selection[0x60]; int buffer; };
struct ScatterOperator : Operator { char selection[0x90]; int buffer; };
struct ErrorStream { char streamData[0x20]; };
void hkErrStream_ctor(ErrorStream*, char* buffer, int size);
void hkOstream_operator_shl_hkOStream_2(ErrorStream*, const char* message);
int hkError_messageError(unsigned id, const char* message, const char* file, int line);
void hkErrStream_dtor(ErrorStream*);

void hclGatherSomeVerticesOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclGatherAllVerticesOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclMeshMeshDeformOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPNOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPNTBOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPNOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPNTOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPNTBOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclSkinOperator_executeCpu_dual(Operator*, ClothBuffer*, TransformSet*, ClothBuffer*, void*);
void hclSkinOperator_executeCpu_linear(Operator*, ClothBuffer*, TransformSet*, ClothBuffer*, void*);
void hclBoneSpaceSkinPOperator_executeCpu(Operator*, TransformSet*, ClothBuffer*);
void hclBoneSpaceSkinPNOperator_executeCpu(Operator*, TransformSet*, ClothBuffer*);
void hclBoneSpaceSkinPNTOperator_executeCpu(Operator*, TransformSet*, ClothBuffer*);
void hclBoneSpaceSkinPNTBOperator_executeCpu(Operator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPOperator_executeCpu(Operator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPNOperator_executeCpu(Operator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPNTOperator_executeCpu(Operator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPNTBOperator_executeCpu(Operator*, TransformSet*, ClothBuffer*);
void hclBlendSomeVerticesOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*, ClothBuffer*);
void hclMoveParticlesOperator_executeCpu(Operator*, ClothSimulation*, ClothBuffer*);
void hclInputConvertOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclOutputConvertOperator_executeCpu(Operator*, ClothBuffer*, ClothBuffer*);
void hclUpdateAllVertexFramesOperator_executeCpu(Operator*, ClothBuffer*);
void hclUpdateSomeVertexFramesOperator_executeCpu(Operator*, ClothBuffer*);
void hclMeshBoneDeformOperator_executeCpu(Operator*, ClothBuffer*, TransformSet*);
void hclSimpleMeshBoneDeformOperator_executeCpu(Operator*, ClothBuffer*, TransformSet*);

void hclOperatorDispatcher_dispatchCpu(Operator* op, const StepInput* input)
{
    ClothInstance* instance = input->instance;
    switch (op->type) {
    case 1: {
        op->hclSimulateOperator_executeCpu(instance, input->timeStep);
        return;
    }
    case 3: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclGatherSomeVerticesOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 2: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclGatherAllVerticesOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 4: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        op->hclCopyVerticesOperator_executeCpu(instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 5: {
        const BufferPair& indices = static_cast<BlendOperator*>(op)->buffers;
        hclMeshMeshDeformOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 26:
    case 27:
    case 28:
    case 29: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        ClothBuffer* first = instance->Active(indices.first);
        ClothBuffer* second = instance->Active(indices.second);
        switch (op->type) {
        case 26:
            hclBoneSpaceMeshMeshDeformPOperator_executeCpu(op, first, second);
            break;
        case 27:
            hclBoneSpaceMeshMeshDeformPNOperator_executeCpu(op, first, second);
            break;
        case 28:
            hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu(op, first, second);
            break;
        case 29:
            hclBoneSpaceMeshMeshDeformPNTBOperator_executeCpu(op, first, second);
            break;
        }
        return;
    }
    case 30:
    case 31:
    case 32:
    case 33: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        ClothBuffer* first = instance->Active(indices.first);
        ClothBuffer* second = instance->Active(indices.second);
        switch (op->type) {
        case 30:
            hclObjectSpaceMeshMeshDeformPOperator_executeCpu(op, first, second);
            break;
        case 31:
            hclObjectSpaceMeshMeshDeformPNOperator_executeCpu(op, first, second);
            break;
        case 32:
            hclObjectSpaceMeshMeshDeformPNTOperator_executeCpu(op, first, second);
            break;
        case 33:
            hclObjectSpaceMeshMeshDeformPNTBOperator_executeCpu(op, first, second);
            break;
        }
        return;
    }
    case 8: {
        SkinOperator* skin = static_cast<SkinOperator*>(op);
        ClothBuffer* first = instance->Active(skin->source);
        ClothBuffer* second = instance->Active(skin->destination);
        TransformSet* transforms = instance->transforms[skin->transformSet];
        if (skin->useNormals)
            hclSkinOperator_executeCpu_dual(op, first, transforms, second, input->scratch);
        else
            hclSkinOperator_executeCpu_linear(op, first, transforms, second, input->scratch);
        return;
    }
    case 18:
    case 19:
    case 20:
    case 21: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        ClothBuffer* second = instance->Active(indices.first);
        TransformSet* transforms = instance->transforms[indices.second];
        switch (op->type) {
        case 18:
            hclBoneSpaceSkinPOperator_executeCpu(op, transforms, second);
            break;
        case 19:
            hclBoneSpaceSkinPNOperator_executeCpu(op, transforms, second);
            break;
        case 20:
            hclBoneSpaceSkinPNTOperator_executeCpu(op, transforms, second);
            break;
        case 21:
            hclBoneSpaceSkinPNTBOperator_executeCpu(op, transforms, second);
            break;
        }
        return;
    }
    case 22:
    case 23:
    case 24:
    case 25: {
        const BufferPair& indices = static_cast<DeformOperator*>(op)->buffers;
        ClothBuffer* second = instance->Active(indices.first);
        TransformSet* transforms = instance->transforms[indices.second];
        switch (op->type) {
        case 22:
            hclObjectSpaceSkinPOperator_executeCpu(op, transforms, second);
            break;
        case 23:
            hclObjectSpaceSkinPNOperator_executeCpu(op, transforms, second);
            break;
        case 24:
            hclObjectSpaceSkinPNTOperator_executeCpu(op, transforms, second);
            break;
        case 25:
            hclObjectSpaceSkinPNTBOperator_executeCpu(op, transforms, second);
            break;
        }
        return;
    }
    case 10: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclBlendSomeVerticesOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second), instance->Active(static_cast<IndexedOperator*>(op)->third));
        return;
    }
    case 11: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclMoveParticlesOperator_executeCpu(op, instance->simulations[indices.first], instance->Active(indices.second));
        return;
    }
    case 14: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclInputConvertOperator_executeCpu(op, instance->buffers[indices.first], instance->buffers[indices.second]);
        return;
    }
    case 15: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclOutputConvertOperator_executeCpu(op, instance->buffers[indices.second], instance->buffers[indices.first]);
        return;
    }
    case 12: {
        hclUpdateAllVertexFramesOperator_executeCpu(op, instance->Active(static_cast<GatherOperator*>(op)->buffer));
        return;
    }
    case 13: {
        hclUpdateSomeVertexFramesOperator_executeCpu(op, instance->Active(static_cast<ScatterOperator*>(op)->buffer));
        return;
    }
    case 16: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclMeshBoneDeformOperator_executeCpu(op, instance->Active(indices.first), instance->transforms[indices.second]);
        return;
    }
    case 17: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclSimpleMeshBoneDeformOperator_executeCpu(op, instance->Active(indices.first), instance->transforms[indices.second]);
        return;
    }
    default: {
        char message[512];
        ErrorStream stream;
        hkErrStream_ctor(&stream, message, sizeof(message));
        hkOstream_operator_shl_hkOStream_2(&stream, "Unknown operator");
        if (hkError_messageError(0x20238843, message, "Operator\\hclOperatorDispatcherCpu.cpp", 346))
            __debugbreak();
        hkErrStream_dtor(&stream);
    }
    }
}
}   // namespace ns_hclOperatorDispatcher_dispatchCpu
