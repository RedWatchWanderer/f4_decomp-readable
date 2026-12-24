// Functions of bsgraphics/BSGraphicsUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <string.h>
#include <intrin.h>
#include "NiObject.h"
#include "BSTArray.h"
#include <wchar.h>
#include "BSScrapArray.h"
#include <new>
#include <emmintrin.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d26960
namespace ns_BSGraphics_Utility_CreateTriShape {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class TriShape;
class Renderer {
public:
  char pad;
  TriShape* CreateTriShape(unsigned int& size, void* data, unsigned long long desc, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class NiObjectNET { public: bool AddExtraData(NiExtraData* d); };
class BSPositionData : public NiExtraData {
public:
  struct VertexDescInfo { unsigned int a, b, c, d; };  // src: reasoned
  static BSPositionData* CreateFromVertexIndexData(void* buf, unsigned short* idx, unsigned int numVerts, unsigned int numIdx, const VertexDescInfo& info, bool skinned);
};
class BSTriShape : public NiObjectNET {
public:
  char pad[0x120];  // NiObjectNET stand-in is empty: base adds 0 bytes
  NiBound kBound;
  char pad2[0x140 - 0x121];
  void* spSkinInstance;  // src: reasoned
  char pad3[8];
  unsigned long long vertexDesc;  // src: reasoned
  char pad4[0x170 - 0x158];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSTriShape(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numTris);
  BSTriShape();
};
namespace BSGraphics {
namespace Utility {
BSTriShape* CreateTriShape(unsigned int auiNumTriangles, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData)
{
  if (auiNumVertices && auiNumTriangles) {
    ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
    unsigned int uibufsize = 0;
    PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
      apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
    char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
    unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
      apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
    TriShape* shape = BSGraphics_gRenderer.CreateTriShape(uibufsize, buf, desc, apIndices, auiNumTriangles * 3);
    BSTriShape* result = new BSTriShape(shape, desc, auiNumVertices, auiNumTriangles);
    if (result && aGeneratePositionData) {
      unsigned long long vd = result->vertexDesc;
      BSPositionData::VertexDescInfo vertexDescInfo;
      vertexDescInfo.a = (unsigned int)((vd << 2) & 0x3c);
      vertexDescInfo.b = (unsigned int)((vd >> 2) & 0x3c);
      vertexDescInfo.c = (unsigned int)((vd >> 14) & 0x3c);
      bool skinned = result->spSkinInstance != 0;
      if (skinned) vertexDescInfo.d = (unsigned int)((vd >> 26) & 0x3c);
      BSPositionData* pd = BSPositionData::CreateFromVertexIndexData(buf, apIndices, auiNumVertices, auiNumTriangles * 3, vertexDescInfo, skinned);
      if (pd) result->AddExtraData(pd);
    }
    heap->Deallocate(buf);
    result->kBound.ComputeFromData(auiNumVertices, apPositions);
    return result;
  }
  return new BSTriShape();
}
}
}
}   // namespace ns_BSGraphics_Utility_CreateTriShape

// @f4 0x141d26d40
namespace ns_BSGraphics_Utility_CreateDynamicTriShape {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class DynamicTriShape;
class Renderer {
public:
  char pad;
  DynamicTriShape* CreateDynamicTriShape(void* data, unsigned int size, unsigned long long desc, unsigned int numVerts, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class BSDynamicTriShape;
void* BSDynamicTriShape_LockDynamicData(BSDynamicTriShape* s);
void BSGeometry_SetRendererData(BSDynamicTriShape* s, BSGraphics::DynamicTriShape* r);
class BSDynamicTriShape {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x1b0 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSDynamicTriShape(unsigned long long desc, unsigned int numVerts, unsigned int numTris, unsigned int dynSize);
  void UnlockDynamicData();
};
namespace BSGraphics {
namespace Utility {
BSDynamicTriShape* CreateDynamicTriShape(unsigned int auiDynamicFlags, unsigned int auiNumTriangles, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, auiDynamicFlags, 0, 0);
  unsigned int stride = (unsigned int)((desc >> 2) & 0x3c);
  char* buf = (char*)heap->Allocate(uibufsize, 8);
  BSDynamicTriShape* result = new BSDynamicTriShape(desc, auiNumVertices, auiNumTriangles, stride * auiNumVertices);
  unsigned short* dyn = (unsigned short*)BSDynamicTriShape_LockDynamicData(result) + 3;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, auiDynamicFlags, dyn, stride);
  DynamicTriShape* shape = BSGraphics_gRenderer.CreateDynamicTriShape(buf, uibufsize, desc, auiNumVertices, apIndices, auiNumTriangles * 3);
  BSGeometry_SetRendererData(result, shape);
  if (apPositions) result->kBound.ComputeFromData(auiNumVertices, apPositions);
  heap->Deallocate(buf);
  result->UnlockDynamicData();
  return result;
}
}
}
}   // namespace ns_BSGraphics_Utility_CreateDynamicTriShape

// @f4 0x141d27060
namespace ns_BSGraphics_Utility_CreateSubIndexTriShape {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class TriShape;
class Renderer {
public:
  char pad;
  TriShape* CreateTriShape(unsigned int& size, void* data, unsigned long long desc, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class BSSubIndexTriShape {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x190 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSSubIndexTriShape(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numTris, unsigned int numSegs);
};
namespace BSGraphics {
namespace Utility {
BSSubIndexTriShape* CreateSubIndexTriShape(unsigned int auiNumTriangles, unsigned int auiNumSegments, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
  char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
  TriShape* shape = BSGraphics_gRenderer.CreateTriShape(uibufsize, buf, desc, apIndices, auiNumTriangles * 3);
  BSSubIndexTriShape* result = new BSSubIndexTriShape(shape, desc, auiNumVertices, auiNumTriangles, auiNumSegments);
  heap->Deallocate(buf);
  result->kBound.ComputeFromData(auiNumVertices, apPositions);
  return result;
}
}
}
}   // namespace ns_BSGraphics_Utility_CreateSubIndexTriShape

// @f4 0x141d27340
namespace ns_BSGraphics_Utility_CreateLineShape {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class LineShape;
class Renderer {
public:
  char pad;
  LineShape* CreateLineShape(void* data, unsigned int size, unsigned long long desc, unsigned int numVerts, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class BSLines {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x170 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSLines(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numLines);
};
namespace BSGraphics {
namespace Utility {
BSLines* CreateLineShape(unsigned int auiNumLines, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
  char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
  LineShape* shape = BSGraphics_gRenderer.CreateLineShape(buf, uibufsize, desc, auiNumVertices, apIndices, auiNumLines * 2);
  heap->Deallocate(buf);
  BSLines* result = new BSLines(shape, desc, auiNumVertices, auiNumLines);
  result->kBound.ComputeFromData(auiNumVertices, apPositions);
  return result;
}
}
}
}   // namespace ns_BSGraphics_Utility_CreateLineShape

// @f4 0x141d27610
namespace ns_BSGraphics_Utility_CreateDynamicLineShape {
// Builds a dynamic line shape: packs the vertex streams into a scrap buffer, creates the
// BSDynamicLines geometry, fills its dynamic data and renderer shape, and computes its bound.

// src: PC_PDB_2019
class ScrapHeap {
public:
    // src: PC_PDB_2019 0x141b13f70
    void* Allocate(size_t size, size_t alignment);
    // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);
    // src: PC_PDB_2019 0x141b0e470
    ScrapHeap* GetThreadScrapHeap();

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
class NiPoint2;
// src: PC_PDB_2019
class NiPoint3;
// src: PC_PDB_2019
class NiColorA;

// src: PC_PDB_2019
class NiBound {
public:
    // src: PC_PDB_2019 0x141bb1a90
    void ComputeFromData(int count, const NiPoint3* points);

    float centerX;
    float centerY;
    float centerZ;
    float radius;
};

// Objects of the Ni hierarchy live on the aligned engine heap.  src: PC_PDB_2019
class NiMemObject {
public:
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }
    void operator delete(void* block) { MemoryManager::Instance().Deallocate(block, true); }
};

namespace BSGraphics {
    // src: PC_PDB_2019
    class DynamicLineShape;

    // src: PC_PDB_2019
    class Renderer {
    public:
        // src: PC_PDB_2019 0x141d0d180
        DynamicLineShape* CreateDynamicLineShape(void* vertexData, uint32_t vertexDataSize, uint64_t vertexDesc,
            uint32_t vertexCount, uint16_t* indices, uint32_t indexCount);
    };
}

// src: PC_PDB_2019
class BSDynamicLines : public NiMemObject {
public:
    // src: PC_PDB_2019 0x142976c50
    BSDynamicLines(uint64_t vertexDesc, uint32_t vertexCount, uint32_t lineCount, uint32_t dynamicDataSize);

    // src: PC_PDB_2019 0x142976db0
    void* LockDynamicData();
    // src: PC_PDB_2019 0x142976de0
    void UnlockDynamicData();

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiBound bound;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
};

void BSGeometry_SetRendererData(BSDynamicLines* geometry, BSGraphics::DynamicLineShape* shape);

extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSGraphics {
namespace Utility {

    // src: PC_PDB_2019 0x141d23c10
    uint64_t PackVertexData(uint32_t vertexCount, NiPoint3* positions, NiPoint2* texCoords0, NiColorA* colors,
        NiPoint3* normals, NiPoint3* binormals, NiPoint3* tangents, NiColorA* texCoords1, NiColorA* texCoords2,
        uint8_t* boneIndices, NiColorA* boneWeights, NiColorA* landData, float* eyeData, char* buffer,
        uint32_t& bufferSize, uint16_t* triangles, uint32_t triangleCount, uint16_t* dynamicData,
        uint32_t dynamicStride);

    // src: PC_PDB_2019 0x141d27610
    BSDynamicLines* CreateDynamicLineShape(uint32_t lineCount, uint32_t indexLineCount, uint16_t* indices,
        uint32_t vertexCount, NiPoint3* positions, NiPoint2* texCoords0, NiColorA* colors, NiPoint3* normals,
        NiPoint3* binormals, NiPoint3* tangents, NiColorA* texCoords1, NiColorA* texCoords2, uint8_t* boneIndices,
        NiColorA* boneWeights, NiColorA* landData, float* eyeData)
    {
        ScrapHeap* scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        uint32_t bufferSize = 0;
        uint64_t vertexDesc = PackVertexData(vertexCount, positions, texCoords0, colors, normals, binormals,
            tangents, texCoords1, texCoords2, boneIndices, boneWeights, landData, eyeData, 0, bufferSize, 0,
            lineCount, 0, 0);
        uint32_t stride = (vertexDesc >> 2) & 0x3C;
        char* buffer = static_cast<char*>(scrapHeap->Allocate(bufferSize, 8));
        BSDynamicLines* lines = new BSDynamicLines(vertexDesc, vertexCount, indexLineCount, stride * vertexCount);
        uint16_t* dynamicData = static_cast<uint16_t*>(lines->LockDynamicData()) + 3;
        PackVertexData(vertexCount, positions, texCoords0, colors, normals, binormals, tangents, texCoords1,
            texCoords2, boneIndices, boneWeights, landData, eyeData, buffer, bufferSize, 0, lineCount,
            dynamicData, stride);
        BSGraphics::DynamicLineShape* shape = BSGraphics_gRenderer.CreateDynamicLineShape(buffer, bufferSize, vertexDesc,
            vertexCount, indices, indexLineCount * 2);
        BSGeometry_SetRendererData(lines, shape);
        lines->UnlockDynamicData();
        if (positions) {
            lines->bound.ComputeFromData(vertexCount, positions);
        }
        scrapHeap->Deallocate(buffer);
        return lines;
    }

}
}
}   // namespace ns_BSGraphics_Utility_CreateDynamicLineShape

// @f4 0x141d27930
namespace ns_BSGraphics_Utility_ConvertHALFToNiPoint3Stream {
void DirectX_PackedVector_XMConvertHalfToFloatStream(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSGraphics_Utility_ConvertHALFToNiPoint3Stream(int64_t argument1,int64_t argument2,uint32_t argument3,uint32_t argument4)

{

  DirectX_PackedVector_XMConvertHalfToFloatStream((uint64_t)(argument2),(uint64_t)(0xc),(uint64_t)(argument1),(uint64_t)(argument4),(uint64_t)(argument3));

  DirectX_PackedVector_XMConvertHalfToFloatStream((uint64_t)(argument2 + 4),(uint64_t)(0xc),(uint64_t)(argument1 + 2),(uint64_t)(argument4),(uint64_t)(argument3));

  DirectX_PackedVector_XMConvertHalfToFloatStream((uint64_t)(argument2 + 8),(uint64_t)(0xc),(uint64_t)(argument1 + 4),(uint64_t)(argument4),(uint64_t)(argument3));

  return;

}
}   // namespace ns_BSGraphics_Utility_ConvertHALFToNiPoint3Stream

// @f4 0x141d279c0
namespace ns_BSGraphics_Utility_ConvertNiPoint3ToHALFStream {
uint64_t DirectX_PackedVector_XMConvertFloatToHalfStream(uint64_t, uint32_t, uint64_t, uint32_t, uint64_t);

uint64_t BSGraphics_Utility_ConvertNiPoint3ToHALFStream(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    DirectX_PackedVector_XMConvertFloatToHalfStream(arg2, static_cast<uint32_t>(static_cast<uint64_t>(12) - 0x4), arg1, 12, static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
    DirectX_PackedVector_XMConvertFloatToHalfStream(arg2 + 0x2, 8, arg1 + 0x4, static_cast<uint32_t>(static_cast<uint64_t>(8) + 0x4), static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
    const uint64_t callResult3 = DirectX_PackedVector_XMConvertFloatToHalfStream(arg2 + 0x4, 8, arg1 + 0x8, static_cast<uint32_t>(static_cast<uint64_t>(8) + 0x4), static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
    return callResult3;
}
}   // namespace ns_BSGraphics_Utility_ConvertNiPoint3ToHALFStream

// @f4 0x141d27a40
namespace ns_BSGraphics_Utility_ConvertFloatToHalfStream {
// src: PC_PDB_2019 0x141d27a40 (function name)
// src: PDB 1.10.155 (parameter names; ConvertFloatToHalf and its parameter)

namespace BSGraphics
{
    namespace Utility
    {
        // One float as a 16-bit float. The sign bit moves down to bit 15. A magnitude above the largest half
        // saturates; one below the smallest normal half is shifted down into a denormal; any other gets the half's
        // exponent bias. The result is rounded to nearest (ties to even) and keeps ten bits of mantissa.
        // This function is defined here, written inline only so the checker accepts a second definition: the
        // original unit defined it beside the function below (its own copy is at 0x141d2d200), and the compiler
        // inlines it there, as in the game.
        inline unsigned short ConvertFloatToHalf(float Value)
        {
            unsigned int bits = *reinterpret_cast<unsigned int*>(&Value);
            unsigned int sign = (bits & 0x80000000) >> 16;
            bits &= 0x7FFFFFFF;

            unsigned int half;
            if (bits > 0x47FFEFFF)
            {
                half = 0x7FFF;
            }
            else
            {
                if (bits < 0x38800000)
                {
                    unsigned int shift = 113 - (bits >> 23);
                    bits = (0x800000 | (bits & 0x7FFFFF)) >> shift;
                }
                else
                {
                    bits += 0xC8000000;
                }
                half = ((bits + 0xFFF + ((bits >> 13) & 1)) >> 13) & 0x7FFF;
            }
            return static_cast<unsigned short>(half | sign);
        }

        // Converts auiCount floats to half precision. The strides are in bytes; with a vertex map, element i of the
        // destination takes the source element the map names, otherwise source element i.
        void ConvertFloatToHalfStream(unsigned short* apDestBuffer, unsigned int auiDestStride, float* apSourceBuffer,
            unsigned int auiSourceStride, unsigned int auiCount, unsigned short* apVertexMap)
        {
            unsigned int sourceStep = auiSourceStride / 4;
            unsigned int destStep = auiDestStride / 2;
            for (unsigned int i = 0; i < auiCount; ++i)
            {
                unsigned int source = apVertexMap ? apVertexMap[i] : i;
                *apDestBuffer = ConvertFloatToHalf(apSourceBuffer[source * sourceStep]);
                apDestBuffer += destStep;
            }
        }
    }
}
}   // namespace ns_BSGraphics_Utility_ConvertFloatToHalfStream

// @f4 0x141d27dc0
namespace ns_BSGraphics_Utility_ConvertFloatToUByteStream {
// src: PC_PDB_2019 0x141d27dc0

namespace BSGraphics {
namespace Utility {

void ConvertFloatToUByteStream(unsigned char* apDestBuffer, unsigned int auiDestStride,
                               float* apSourceBuffer, unsigned int auiSourceStride,
                               unsigned int auiCount, float afMin, float afMax,
                               unsigned short* apVertexMap)
{
    unsigned int i = 0;
    const float fScale = 255.0f / (afMax - afMin);
    const unsigned int uiSrcStride = auiSourceStride >> 2;
    unsigned char* pDest = apDestBuffer;

    for (; i < auiCount; ++i) {
        const unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
        *pDest = (unsigned char)(__int64)((apSourceBuffer[uiIndex * uiSrcStride] - afMin) * fScale);
        pDest += auiDestStride;
    }
}

}  // namespace Utility
}  // namespace BSGraphics
}   // namespace ns_BSGraphics_Utility_ConvertFloatToUByteStream

// @f4 0x141d27f50
namespace ns_BSGraphics_Utility_ConvertUByteToFloatStream {
// src: PC_PDB_2019 0x141d27f50
namespace BSGraphics { namespace Utility {

void ConvertUByteToFloatStream(float* apDestBuffer, unsigned int auiDestStride,
                               unsigned char const* apSourceBuffer, unsigned int auiSourceStride,
                               unsigned int auiCount, float afMin, float afMax,
                               unsigned short* apVertexMap)
{
    float fScale = 255.0f / (afMax - afMin);
    for (unsigned int i = 0; i < auiCount; i++) {
        unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
        *apDestBuffer = (float)apSourceBuffer[uiIndex * auiSourceStride] * (1.0f / fScale) + afMin;
        apDestBuffer += auiDestStride;
    }
}

}}
}   // namespace ns_BSGraphics_Utility_ConvertUByteToFloatStream

// @f4 0x141d28110
namespace ns_BSGraphics_Utility_CopyNiColorAToFloat {
// A 16-byte record of four 32-bit values.
struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

// BSGraphics_Utility_CopyNiColorAToFloat: copies the four fields of src into dst.
void BSGraphics_Utility_CopyNiColorAToFloat(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace ns_BSGraphics_Utility_CopyNiColorAToFloat

// @f4 0x141d28130
namespace ns_BSGraphics_Utility_CopyNiColorToFloat {
struct Value
{
    uint32_t elements[3];
};

void BSGraphics_Utility_CopyNiColorToFloat(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace ns_BSGraphics_Utility_CopyNiColorToFloat

// @f4 0x141d28150
namespace ns_BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape {
template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LoadBinary(NiStream &);
  virtual void LinkObject(NiStream &);
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual const NiControllerManager *IsNiControllerManager() const;
};
class NiCollisionObject : public NiObject {
public:
  NiAVObject *m_pkSceneObject;
  virtual void SetSceneGraphObject(NiAVObject *);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *object) {
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  void *m_spControllers, *pExtra;
  NiExtraData *GetExtraData(const BSFixedString &) const;
  bool RemoveExtraData(const BSFixedString &);
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual bool GetAppCulled() const;
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  char m_kWorldBound[16];
  NiTransform m_kPreviousWorld;
  NiPointer<NiCollisionObject> m_spCollisionObject;
  unsigned __int64 m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned m_lodAndType;
  void CopyTransforms(const NiAVObject *);
};
class NiBinaryExtraData : public NiExtraData {
public:
  char *m_pcBinaryData;
  unsigned m_uiSize;
};
class BSShaderProperty : public NiObjectNET {
public:
  float fAlpha;
  int iLastRenderPassState;
  unsigned __int64 ulFlags;
  unsigned __int64 GetFlag(unsigned n) const { return (ulFlags & (1ull << n)); }
  virtual int Type() const;
  virtual void Update(NiUpdateData &);
  virtual bool SetupGeometry(BSGeometry *);
};
class NiDefaultAVObjectPalette : public NiObject {
public:
  virtual NiAVObject *GetAVObject(const BSFixedString &);
  virtual void SetAVObject(const BSFixedString &, NiAVObject *);
};
class BSGeometrySegmentData;
namespace BSSkin {
class Instance;
}
namespace BSGraphics {
typedef unsigned __int64 VertexDesc;
class TriShape {
public:
  VertexDesc uiVertexDesc;
};
class DynamicTriShape;
class Renderer {
public:
  DynamicTriShape *ConvertTriShapeToDynamicTriShape(TriShape *, unsigned);
};
} // namespace BSGraphics
class BSGeometry : public NiAVObject {
public:
  char kModelBound[16];
  NiAlphaProperty *spAlphaProperty;
  NiPointer<BSShaderProperty> spShaderProperty;
  BSSkin::Instance *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  BSGraphics::VertexDesc uiVertexDesc;
  unsigned char ucType;
  char registration[7];
  virtual void UpdatePropertyControllers(NiUpdateData &);
  virtual BSGeometrySegmentData *GetSegmentData() const;
  virtual void SetSegmentData(BSGeometrySegmentData *);
  BSGraphics::VertexDesc GetVertexDesc() const;
  void SetSkinInstance(BSSkin::Instance *);
  __forceinline void SetShaderProperty(BSShaderProperty *property) {
    if (property)
      property->SetupGeometry(this);
    spShaderProperty = property;
  }
  __forceinline void SetCollisionObject(NiCollisionObject *object) {
    m_spCollisionObject = object;
    if (m_spCollisionObject.m_pObject &&
        m_spCollisionObject.m_pObject->m_pkSceneObject != this)
      m_spCollisionObject.m_pObject->SetSceneGraphObject(this);
  }
};
class __declspec(align(16)) BSTriShape : public BSGeometry {
public:
  unsigned TriangleCount;
  unsigned short VertexCount;
  unsigned GetVertexCount() const { return VertexCount; }
  unsigned GetTriangleCount() const { return TriangleCount; }
};
class BSDynamicTriShape : public BSTriShape {
public:
  char dynamicGeometry[64];
  BSDynamicTriShape(BSGraphics::VertexDesc, unsigned, unsigned, unsigned);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 16, true);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, true);
  }
  void UnlockDynamicData();
};
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern const BSFixedString BSDynPosData_TagS;
// The returned vertex buffer is the destination of the checked copy.
extern void *BSDynamicTriShape_LockDynamicData(BSDynamicTriShape *);
// The second argument is the renderer's new shape. The callee also copies its
// descriptor.
extern void BSGeometry_SetRendererData(BSGeometry *, BSGraphics::DynamicTriShape *);
extern void NiObjectNET_SetName_NiObjectNET(NiObjectNET *, BSFixedString &&);
struct CopyExtraData {
  BSDynamicTriShape *&geometry;
};
extern int NiObjectNET_ForEachExtraData_lambda_4d91f0af(const NiObjectNET *, const CopyExtraData &);

namespace BSGraphics {
namespace Utility {
__forceinline VertexDesc MakeDynamicVertexDesc(VertexDesc desc,
                                               bool preserveAttribute8) {
  desc &= ~(1ull << 44);
  desc |= 1ull << 54;
  if (!preserveAttribute8)
    desc |= 1ull << 62;
  unsigned stride = unsigned(desc << 2) & 60;
  desc = (desc & ~15ull) | (VertexDesc(stride - 8) >> 2);
  desc = (desc & ~0xf0ull) | (12ull << 2);
  for (unsigned attribute = 1; attribute < 10; ++attribute) {
    unsigned shift = attribute * 4 + 2;
    unsigned offset = unsigned(desc >> shift) & 60;
    if (offset >= 8)
      desc = (desc & ~(60ull << shift)) | (VertexDesc(offset - 8) << shift);
  }
  if (!preserveAttribute8)
    desc = (desc & ~(15ull << 36)) | (2ull << 36);
  return desc;
}
// src: PC_PDB_2019 0x141d28150
BSDynamicTriShape *
ConvertBSTriShapeToBSDynamicTriShape(BSTriShape *apTriShape,
                                     NiDefaultAVObjectPalette *apObjectPal) {
  BSDynamicTriShape *pgeom = 0;
  if (apTriShape->spShaderProperty.m_pObject) {
    NiBinaryExtraData *vertices = static_cast<NiBinaryExtraData *>(
        apTriShape->GetExtraData(BSDynPosData_TagS));
    if (vertices) {
      BSShaderProperty *shader = apTriShape->spShaderProperty.m_pObject;
      bool preserveAttribute8 = shader && shader->GetFlag(17) > 0;
      unsigned size = apTriShape->GetVertexCount() * 12;
      pgeom = new BSDynamicTriShape(apTriShape->GetVertexDesc(),
                                    apTriShape->GetVertexCount(),
                                    apTriShape->GetTriangleCount(), size);
      void *data = BSDynamicTriShape_LockDynamicData(pgeom);
      memcpy_s(data, size, vertices->m_pcBinaryData, size);
      apTriShape->RemoveExtraData(BSDynPosData_TagS);
      pgeom->UnlockDynamicData();
      TriShape *renderer = apTriShape->pRendererData;
      VertexDesc vertexDesc = renderer->uiVertexDesc;
      if (!((static_cast<unsigned char>(vertexDesc >> 2)) & 60))
        renderer->uiVertexDesc =
            MakeDynamicVertexDesc(vertexDesc, preserveAttribute8);
      BSGeometry_SetRendererData(pgeom, BSGraphics_gRenderer.ConvertTriShapeToDynamicTriShape(
                               renderer, apTriShape->GetVertexCount()));
      pgeom->AttachProperty(apTriShape->spAlphaProperty);
      pgeom->SetShaderProperty(apTriShape->spShaderProperty.m_pObject);
      pgeom->SetSegmentData(apTriShape->GetSegmentData());
      pgeom->CopyTransforms(apTriShape);
      NiObjectNET_SetName_NiObjectNET(pgeom, static_cast<BSFixedString &&>(apTriShape->m_kName));
      pgeom->SetCollisionObject(apTriShape->m_spCollisionObject.m_pObject);
      pgeom->m_uFlags = apTriShape->m_uFlags;
      pgeom->SetSkinInstance(apTriShape->spSkinInstance);
      CopyExtraData copy = {pgeom};
      NiObjectNET_ForEachExtraData_lambda_4d91f0af(apTriShape, copy);
    }
  }
  if (apObjectPal) {
    apObjectPal->GetAVObject(apTriShape->m_kName);
    apObjectPal->SetAVObject(apTriShape->m_kName, pgeom);
  }
  return pgeom;
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace ns_BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape

// @f4 0x141d28660
namespace ns_BSGraphics_Utility_ConvertBSDynamicTriShapeToBSTriShape_NiNode {
class NiNode;
struct NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSTriShape;
class BSDynamicTriShape;
class BSMeshLODTriShape;
class BSSubIndexTriShape;
class NiStream;
class NiCloningProcess;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiCullingProcess;
class NiUpdateData;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual NiObject* AsGeometryVariant();
    virtual BSTriShape* AsTriShape();
    virtual BSDynamicTriShape* AsDynamicTriShape();
    virtual BSMeshLODTriShape* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual BSSubIndexTriShape* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T> class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool AddExtraData(NiExtraData* extraData);

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

struct NiTransform { float m_rotation[3][4]; NiPoint3 m_translation; float m_scale; };
struct NiBound { NiPoint3 m_center; float m_radius; };

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool transform, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);
    virtual void UpdateTransformAndBounds(NiUpdateData& data);
    virtual void UpdateTransforms(NiUpdateData& data);
    virtual void UpdateLocalBound();
    virtual void UpdateWorldTransform();
    virtual void OnVisible(NiCullingProcess& culling);

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void InsertChildAt(unsigned int index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detachedChild);
    virtual void DetachChildAt(unsigned int index);
    virtual void DetachChildAt(unsigned int index, NiPointer<NiAVObject>& detachedChild);
    virtual void SetAt(unsigned int index, NiAVObject* child);
    virtual void SetAt(unsigned int index, NiAVObject* child, NiPointer<NiAVObject>& replacedChild);

    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

class BSGeometry : public NiAVObject {};
class BSTriShape : public BSGeometry {};
class BSDynamicTriShape : public BSTriShape {};
extern const BSFixedString BSEyeCenterExtraData_Key;

namespace BSGraphics {
namespace Utility {
BSTriShape* ConvertBSDynamicTriShapeToBSTriShape(BSDynamicTriShape* shape);

// src: PC_PDB_2019 0x141d28660
void ConvertBSDynamicTriShapeToBSTriShape(NiNode* node)
{
    for (unsigned int index = 0; index < node->GetArrayCount(); ++index) {
        NiAVObject* child = node->GetAt(index);
        NiNode* childNode = child->AsNode();
        BSDynamicTriShape* dynamicShape = child->AsDynamicTriShape();
        if (childNode) {
            ConvertBSDynamicTriShapeToBSTriShape(childNode);
        } else if (dynamicShape) {
            NiPointer<NiExtraData> extraData = dynamicShape->GetExtraData(BSEyeCenterExtraData_Key);
            BSTriShape* shape = ConvertBSDynamicTriShapeToBSTriShape(dynamicShape);
            if (extraData)
                shape->AddExtraData(extraData);
            node->SetAt(index, shape);
        }
    }
}
}
}
}   // namespace ns_BSGraphics_Utility_ConvertBSDynamicTriShapeToBSTriShape_NiNode

// @f4 0x141d28760
namespace ns_BSGraphics_Utility_ConvertLineConnectivityListToIndexList {
uint32_t BSGraphics_Utility_ConvertLineConnectivityListToIndexList(uint32_t count, const uint8_t* flags, uint16_t* out)
{
    uint32_t outIndex = 0;
    uint32_t i = 0;

    if (count != 0)
    {
        do
        {
            if (*flags != 0)
            {
                out[outIndex] = (uint16_t)i;
                out[outIndex + 1] = (uint16_t)(i + 1);
                outIndex += 2;
            }
            ++i;
            ++flags;
        } while (i < count);
    }

    return outIndex;
}
}   // namespace ns_BSGraphics_Utility_ConvertLineConnectivityListToIndexList

// @f4 0x141d29fa0
namespace ns_BSGraphics_Utility_SetClearColor {
// Logs the point.  src: reasoned name
extern "C" void BSGraphics_Renderer_SetClearColor(void* aLog, float aX, float aY, float aZ, float aW);

// The log channel.  src: reasoned name
extern "C" char BSGraphics_gRenderer[];

// The four-float point.  src: reasoned name
struct Point4
{
    float m_x;  // 0x00
    float m_y;  // 0x04
    float m_z;  // 0x08
    float m_w;  // 0x0c
};

// Logs the point.
// src: reasoned name
void BSGraphics_Utility_SetClearColor(Point4* point)
{
    BSGraphics_Renderer_SetClearColor(BSGraphics_gRenderer, point->m_x, point->m_y, point->m_z, point->m_w);
}
}   // namespace ns_BSGraphics_Utility_SetClearColor

// @f4 0x141d2b380
namespace ns_BSGraphics_Utility_AttachCustomizationRemapExtraData {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static __forceinline MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSFixedString
{
    const char* m_data;
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();

private:
    BSFixedString m_name;
};

class NiBinaryExtraData : public NiExtraData
{
public:
    __forceinline NiBinaryExtraData(unsigned int size, unsigned char* bytes)
    {
        m_size = size;
        m_data = bytes;
    }
    virtual ~NiBinaryExtraData();

    static __forceinline void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);

    unsigned char* m_data;
    unsigned int m_size;
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool AddExtraData(NiExtraData* extraData);
};

class BSTriShape : public NiObjectNET
{
public:
    unsigned char m_geometryState[0x154];
    unsigned short m_numVertices;
};

extern const BSFixedString CustomizationRemapExtraDataKey;

// Assigns the extra data's BSFixedString name.
extern "C" void NiExtraData_SetName(NiExtraData* extraData, const BSFixedString& name);

namespace BSGraphics
{
namespace Utility
{
    bool CreateCustomizationRemapData(BSTriShape* source, BSTriShape* target, unsigned char* remapData);
    void AttachCustomizationRemapExtraData(BSTriShape* source, BSTriShape* target);
}
}

// src: PC_PDB_2019 0x141d2b380
void BSGraphics::Utility::AttachCustomizationRemapExtraData(BSTriShape* source, BSTriShape* target)
{
    const NiBinaryExtraData* existing = static_cast<const NiBinaryExtraData*>(target->GetExtraData(CustomizationRemapExtraDataKey));
    if (existing && existing->m_data)
        return;

    const unsigned int size = target->m_numVertices * 3 * sizeof(float);
    if (!size)
        return;

    unsigned char* remapData = static_cast<unsigned char*>(MemoryManager::GetSingleton().Allocate(size, 0, false));
    NiBinaryExtraData* extraData = new NiBinaryExtraData(size, remapData);
    NiExtraData_SetName(extraData, CustomizationRemapExtraDataKey);
    CreateCustomizationRemapData(source, target, remapData);
    target->AddExtraData(extraData);
}
}   // namespace ns_BSGraphics_Utility_AttachCustomizationRemapExtraData

// @f4 0x141d2b4b0
namespace ns_BSGraphics_Utility_GetCustomizationRemapExtraData {
uint64_t NiObjectNET_GetExtraData(uint64_t, uint64_t);

extern unsigned char CustomizationRemapExtraDataKey[];

uint64_t BSGraphics_Utility_GetCustomizationRemapExtraData(uint64_t arg1)
{
    const uint64_t callResult1 = NiObjectNET_GetExtraData(arg1, reinterpret_cast<uintptr_t>(CustomizationRemapExtraDataKey));
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x18);
        return value2;
    }
    return callResult1;
}
}   // namespace ns_BSGraphics_Utility_GetCustomizationRemapExtraData

// @f4 0x141d2b4e0
namespace ns_BSGraphics_Utility_GetCustomizationRemapNewBonesExtraData {
struct NiExtraData
{
    void* unk00; // +0x00
    void* unk08; // +0x08
    void* unk10; // +0x10
    void* unk18; // +0x18
    unsigned int unk20; // +0x20
};

extern uint8_t CustomizationRemapNewBonesExtraDataKey_BSGraphicsUtility;
extern "C" void* NiObjectNET_GetExtraData(void* apTriShape, void* apName);

unsigned char* BSGraphics_Utility_GetCustomizationRemapNewBonesExtraData(void* apSrcTriShape, unsigned int& auiNewBones)
{
    unsigned char* result = 0;
    NiExtraData* pData = static_cast<NiExtraData*>(NiObjectNET_GetExtraData(apSrcTriShape, &CustomizationRemapNewBonesExtraDataKey_BSGraphicsUtility));
    if (pData)
    {
        unsigned long long count = (&pData->unk20)[0];
        unsigned char* pointer = static_cast<unsigned char*>((&pData->unk18)[0]);
        const unsigned long long& value = count;
        unsigned long long quotient = value / 0xd0;
        unsigned long long remainder = value % 0xd0;
        if (remainder != 0)
        {
            (&auiNewBones)[0] = 0;
        }
        else
        {
            (&auiNewBones)[0] = static_cast<unsigned int>(quotient);
            result = pointer;
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_Utility_GetCustomizationRemapNewBonesExtraData

// @f4 0x141d2f000
namespace ns_BSScrapArray_BSTriShape_ctor_void {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_BSTriShape_ctor_void(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSTriShape_ctor_void

// @f4 0x141d2f030
namespace ns_BSStaticStringT_10_ctor {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

void BSStringT_char_10_FixedLengthMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSStaticStringT_10_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSStringT_char_10_FixedLengthMemoryManagementPol_Set(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace ns_BSStaticStringT_10_ctor

// @f4 0x141d2f060
namespace ns_BSStaticStringT_128_ctor {
uint64_t BSStringT_char_128_FixedLengthMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

uint64_t BSStaticStringT_128_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x88) = 0;
    BSStringT_char_128_FixedLengthMemoryManagementPol_Set(arg1, arg2, 0);
    return arg1;
}
}   // namespace ns_BSStaticStringT_128_ctor

// @f4 0x141d2f090
namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_ctor {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

void BSStringT_char_10_FixedLengthMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSStringT_char_10_FixedLengthMemoryManagementPol_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSStringT_char_10_FixedLengthMemoryManagementPol_Set(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_ctor

// @f4 0x141d2f0c0
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_ctor {
struct Object;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
	unsigned int u88;
};

void BSStringT_char_128_FixedLengthMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSStringT_char_128_FixedLengthMemoryManagementPol_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u80 = 0;
	apThis->u88 = 0;
	BSStringT_char_128_FixedLengthMemoryManagementPol_Set(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_ctor

// @f4 0x141d2f0f0
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_ctor_void {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BSTriShape_BSScrapArrayAllocator_ctor_void(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_ctor_void

// @f4 0x141d2f120
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x141d2f1e0
namespace ns_NiBinaryExtraData_ctor_u_int_char {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
};

extern void* NiBinaryExtraData_vftable[];
void NiExtraData_ctor_void();

Object* NiBinaryExtraData_ctor_u_int_char(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	NiExtraData_ctor_void();
	apThis->u20 = (unsigned int)auiArg1;
	apThis->pVtable = NiBinaryExtraData_vftable;
	apThis->u18 = auiArg2;
	return apThis;
}
}   // namespace ns_NiBinaryExtraData_ctor_u_int_char

// @f4 0x141d2f2a0
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor {
class BSTriShape;
class ScrapHeap;

struct BSTObjectArenaScrapAllocBase {
    ~BSTObjectArenaScrapAllocBase();
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void Deallocate(void* storage) const;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    unsigned int count;

    void FreeFrontPage(Page* page, Page* next)
    {
        if (page == tail) {
            write = 0;
            read = 0;
            tailLink = &head;
            tail = 0;
        } else {
            read = next->items;
        }
        this->Deallocate(page);
        head = next;
    }

public:
    ~BSTObjectArena();
};

// src: PC_PDB_2019 0x141d2f2a0
template <>
BSTObjectArena<BSTriShape*, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    while (count) {
        ++read;
        Page* page = head;
        Page** endLink = &page->next;
        if (read >= reinterpret_cast<BSTriShape**>(endLink))
            FreeFrontPage(page, *endLink);
        --count;
    }
    while (head) {
        Page* next = head->next;
        FreeFrontPage(head, next);
    }
    tailLink = &head;
    tail = 0;
    write = 0;
    read = 0;
    while (freePages) {
        Page* next = freePages->next;
        this->Deallocate(freePages);
        freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x141d2f3c0
namespace ns_NiPointer_BSEyeCenterExtraData_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_BSEyeCenterExtraData_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_BSEyeCenterExtraData_dtor

// @f4 0x141d2f3e0
namespace ns_NiParticlesData_SortData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class NiParticlesData
{
public:
    struct SortData
    {
        ~SortData();

        float SortDir[4];
        BSScrapArray<unsigned short> usRenderOrderA;
        BSScrapArray<float> fDepthA;
    };
};

// src: PC_PDB_2019 0x141d2f3e0
NiParticlesData::SortData::~SortData()
{
}
}   // namespace ns_NiParticlesData_SortData_dtor

// @f4 0x141d2f560
namespace ns_BSStaticStringT_128_operator_add_assign {
void BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign(void* apThis);

void* BSStaticStringT_128_operator_add_assign(void* apThis)
{
	BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign(apThis);
	return apThis;
}
}   // namespace ns_BSStaticStringT_128_operator_add_assign

// @f4 0x141d2f580
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign {
extern "C" {
bool __fastcall BSStringT_char_128_FixedLengthMemoryManagementPol_Set(void* self, const char* str, size_t minSize);
}

struct BSStringT_141d2f580 {
    uint8_t kBuf[0x80];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_141d2f580& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x141d2f580
BSStringT_141d2f580& BSStringT_141d2f580::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_char_128_FixedLengthMemoryManagementPol_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_char_128_FixedLengthMemoryManagementPol_Set(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign

// @f4 0x141d2f720
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_Add_BSGraphicsUtility {
// src: PDB 1.10.155

class BSTriShape;

extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct LocalFunctor {
    void* vftable;
    BSScrapArrayAllocator* allocator;
    __forceinline LocalFunctor(BSScrapArrayAllocator* a) : vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

template <>
uint32_t BSTArray<BSTriShape*, BSScrapArrayAllocator>::Add(BSTriShape* const& item) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSTriShape*));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<BSTriShape**>(data) + idx) BSTriShape*(item);
    }
    return idx;
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_Add_BSGraphicsUtility

// @f4 0x141d2f790
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Add {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Add(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x141d2f7c0
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_AddUninitialized_BSGraphicsUtility {
// src: PC_PDB_2019 0x141d2f7c0 (BSGraphics/BSGraphicsUtility.cpp)
// BSTArray<NiAVObject const*, BSTArrayHeapAllocator>::AddUninitialized()


class NiAVObject;

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int AddUninitialized()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_AddUninitialized_BSGraphicsUtility

// @f4 0x141d2fa40
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin_void {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin_void(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin_void

// @f4 0x141d2fab0
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x141d2fc00
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x141d2fec0
namespace ns_BSGraphics_Utility_IntersectTriangle {
extern const __m128 DirectX_g_XMMask3;

inline __m128 cross3(__m128 lhs, __m128 rhs)
{
    __m128 lhsYZX = _mm_shuffle_ps(lhs, lhs, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 rhsZXY = _mm_shuffle_ps(rhs, rhs, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 first = _mm_mul_ps(lhsYZX, rhsZXY);
    __m128 lhsZXY = _mm_shuffle_ps(lhsYZX, lhsYZX, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 rhsYZX = _mm_shuffle_ps(rhsZXY, rhsZXY, _MM_SHUFFLE(3, 1, 0, 2));
    return _mm_and_ps(_mm_sub_ps(first, _mm_mul_ps(lhsZXY, rhsYZX)), DirectX_g_XMMask3);
}

inline __m128 dot3(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    product = _mm_add_ss(product, yz);
    return _mm_shuffle_ps(product, product, 0);
}

inline bool firstLaneSet(__m128 mask)
{
    return _mm_cvtsi128_si32(_mm_castps_si128(mask)) != 0;
}

inline __m128 either(__m128 a, __m128 b)
{
    return _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(a), _mm_castps_si128(b)));
}

// src: reasoned from the ray, triangle, barycentric coordinates and hit point
bool BSGraphics_Utility_IntersectTriangle(const __m128& origin, const __m128& direction,
                          const __m128& v0, const __m128& v1, const __m128& v2,
                          bool cullBackFaces, __m128& hit, float& distance,
                          float& baryU, float& baryV)
{
    __m128 edge1 = _mm_sub_ps(v1, v0);
    __m128 edge2 = _mm_sub_ps(v2, v0);
    __m128 p = cross3(direction, edge2);
    __m128 det = dot3(edge1, p);
    __m128 zero = _mm_setzero_ps();
    __m128 u, v, t;
    if (_mm_cvtss_f32(det) >= 0.00001f) {
        __m128 s = _mm_sub_ps(origin, v0);
        u = dot3(s, p);
        if (firstLaneSet(either(_mm_cmplt_ps(u, zero), _mm_cmplt_ps(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(_mm_cmplt_ps(v, zero), _mm_cmpgt_ps(_mm_add_ps(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(_mm_cmplt_ps(t, zero)))
            return false;
    } else if (!(_mm_cvtss_f32(det) > -0.00001f) && !cullBackFaces) {
        __m128 s = _mm_sub_ps(origin, v0);
        u = dot3(s, p);
        if (firstLaneSet(either(_mm_cmpgt_ps(u, zero), _mm_cmpgt_ps(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(_mm_cmpgt_ps(v, zero), _mm_cmplt_ps(_mm_add_ps(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(_mm_cmpgt_ps(t, zero)))
            return false;
    } else {
        return false;
    }
    __m128 inverse = _mm_div_ps(_mm_set1_ps(1.0f), det);
    t = _mm_mul_ps(t, inverse);
    baryU = _mm_cvtss_f32(_mm_mul_ps(u, inverse));
    baryV = _mm_cvtss_f32(_mm_mul_ps(v, inverse));
    distance = _mm_cvtss_f32(t);
    hit = _mm_add_ps(_mm_mul_ps(direction, _mm_shuffle_ps(t, t, 0)), origin);
    return true;
}
}   // namespace ns_BSGraphics_Utility_IntersectTriangle

// @f4 0x142af6d30
namespace ns_init_BSGraphics_Utility_CustomizationRemapExtraDataKey {
class BSFixedString;

extern BSFixedString CustomizationRemapExtraDataKey;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSGraphics_Utility_CustomizationRemapExtraDataKey();

// src: The initializer's string literal supplies the name.
void InitializeCustomizationRemapDataFixedString()
{
    BSFixedString_ctor_char(&CustomizationRemapExtraDataKey, "CustomizationRemapData");
    atexit_atonexit(atexit_BSGraphics_Utility_CustomizationRemapExtraDataKey);
}
}   // namespace ns_init_BSGraphics_Utility_CustomizationRemapExtraDataKey

// @f4 0x142af6d60
namespace ns_init_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey {
class BSFixedString;

extern BSFixedString CustomizationRemapNewBonesExtraDataKey_BSGraphicsUtility;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey();

// src: The initializer's string literal supplies the name.
void InitializeCustomizationRemapNewBonesDataFixedString()
{
    BSFixedString_ctor_char(&CustomizationRemapNewBonesExtraDataKey_BSGraphicsUtility, "CustomizationRemapNewBonesData");
    atexit_atonexit(atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey);
}
}   // namespace ns_init_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey

// @f4 0x142bff6c0
namespace ns_atexit_BSGraphics_Utility_CustomizationRemapExtraDataKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CustomizationRemapExtraDataKey;
void BSFixedString_dtor(void *object);

void atexit_BSGraphics_Utility_CustomizationRemapExtraDataKey() { BSFixedString_dtor(&CustomizationRemapExtraDataKey); }
}   // namespace ns_atexit_BSGraphics_Utility_CustomizationRemapExtraDataKey

// @f4 0x142bff6d0
namespace ns_atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CustomizationRemapNewBonesExtraDataKey_BSGraphicsUtility;
void BSFixedString_dtor(void *object);

void atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey() { BSFixedString_dtor(&CustomizationRemapNewBonesExtraDataKey_BSGraphicsUtility); }
}   // namespace ns_atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey
