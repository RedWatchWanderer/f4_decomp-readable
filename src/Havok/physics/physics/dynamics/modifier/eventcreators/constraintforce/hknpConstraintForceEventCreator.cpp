// Functions of Havok/physics/physics/dynamics/modifier/eventcreators/constraintforce/hknpConstraintForceEventCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141789080
struct hkBlockStreamCommandWriter
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(void* command);
};

struct Object
{
    uint16_t type;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint32_t value;
};

class hknpWorld;
class hknpBodyQuality;
class hknpMaterial;
class hknpMotionProperties;
class hknpModifierManager;
class hknpShapeTagCodec;
class hknpDeactivationThreadData;
class hknpSolverStepInfo;
class hknpDeactivationStepInfo;
class hknpSpaceSplitterData;
class hkThreadLocalBlockStreamAllocator;
class hkBlockStreamAllocator;
struct hknpSimulationThreadContext
{
    hknpWorld* m_world;
    hknpBodyQuality* m_qualities;
    void* unk010;
    hknpMaterial* m_materials;
    void* unk020;
    hknpMotionProperties* m_motionProperties;
    hknpModifierManager* m_modifierManager;
    hknpShapeTagCodec* m_shapeTagCodec;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    hknpDeactivationThreadData* m_deactivationData;
    hknpSolverStepInfo* m_solverStepInfo;
    hknpDeactivationStepInfo* m_deactivationStepInfo;
    void* m_cellIdxToGlobalSolverId;
    hknpSpaceSplitterData* m_spaceSplitterData;
    void* unk268;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    void* unk288;
    void* unk290;
    void* unk298;
    hkBlockStreamAllocator* m_commandBlockStream_m_allocator;
    void* unk2a8;
    void* m_commandBlockStream_m_blockStreamPpu;
    void* unk2b8;
    void* m_commandBlockStream_m_blocks_m_data;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    hkBlockStreamCommandWriter* m_commandWriter;
};

void hknpConstraintForceEventCreator_postConstraintExport(void* unused, hknpSimulationThreadContext* context, uint32_t* valuePtr)
{
    hkBlockStreamCommandWriter* target = context->m_commandWriter;
    Object command;
    command.unk02 = 0x0300;
    command.unk04 = 0x0015;
    command.type = 0x10;
    command.value = *valuePtr;
    target->exec(&command);
}
