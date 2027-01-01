// Functions of bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x14289c640  bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator.cpp:54

struct HeapArray {
  static void *operator new[](size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
};

struct EnvmapSlot : HeapArray {
  void *pFirst;
  unsigned int a, b;
  EnvmapSlot() : pFirst(0), a(0), b(0) {}
};
struct EnvmapCounter : HeapArray {
  unsigned int uiValue;
  EnvmapCounter() : uiValue(0) {}
};
struct EnvmapValue : HeapArray {
  unsigned int uiValue;
};

extern unsigned int BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame_uValue_str;
extern EnvmapSlot *BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
extern EnvmapCounter *BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;
extern EnvmapValue *BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;

namespace BSDFCompositeShaderEnvmapAccumulator {
// src: PC_PDB_2019 0x14289c640
void Init() {
  unsigned int maxNumberOfCubemapsPerFrameC = BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame_uValue_str;
  BSDFCompositeShaderEnvmapAccumulator_sliceInfo = new EnvmapSlot[maxNumberOfCubemapsPerFrameC];
  BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo = new EnvmapCounter[maxNumberOfCubemapsPerFrameC];
  BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd = new EnvmapValue[maxNumberOfCubemapsPerFrameC];
  for (unsigned int i = 0; i < maxNumberOfCubemapsPerFrameC; ++i) {
    BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[i].uiValue = 0;
    BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[i].uiValue = 0;
  }
}
}  // namespace BSDFCompositeShaderEnvmapAccumulator
