// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1407c2140
namespace ns_BGSTerrainManager_GetDiffuseTextureForPoint {
// Opaque node type walked by the lookup helpers in this unit.
struct SearchNode;

// Lookup helpers bound to their addresses in the shared registry.
SearchNode* BGSTerrainNode_GetChunkForPoint(SearchNode* node, void* context, bool includeSecondary);
void* BGSTerrainChunk_GetTexture(SearchNode* node, bool alternate);

// Owner object whose primary node lives at offset 0x10.
struct SearchOwner {
    void* unk00;
    void* unk08;
    SearchNode* primaryNode;
};

// Resolves the owner's primary node through the lookup helper and reads its payload.
void* BGSTerrainManager_GetDiffuseTextureForPoint(SearchOwner* owner, void* context) {
    SearchNode* node = owner->primaryNode;
    if (node) {
        SearchNode* found = BGSTerrainNode_GetChunkForPoint(node, context, false);
        if (found) {
            return BGSTerrainChunk_GetTexture(found, false);
        }
    }
    return nullptr;
}
}   // namespace ns_BGSTerrainManager_GetDiffuseTextureForPoint

// @f4 0x1407c2180
namespace ns_BGSTerrainManager_GetNormalTextureForPoint {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 BGSTerrainNode_GetChunkForPoint(unsigned __int64, unsigned __int64, unsigned int);
unsigned int BGSTerrainChunk_GetTexture(unsigned __int64, unsigned int);

unsigned int BGSTerrainManager_GetNormalTextureForPoint(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned __int64 r0 = BGSTerrainNode_GetChunkForPoint(v0, auiArg1, 0);
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return BGSTerrainChunk_GetTexture(v1, 1);

	}
	}
	return 0;
}
}   // namespace ns_BGSTerrainManager_GetNormalTextureForPoint

// @f4 0x1407c21c0
namespace ns_BGSTerrainManager_GetChunkForPoint {
extern void* BGSTerrainNode_GetChunkForPoint(void* object);

struct Object
{
    uint8_t unknown000[0x10];
    void* unknown010;
};

void* BGSTerrainManager_GetChunkForPoint(Object* object)
{
    void* field = object->unknown010;
    if (field)
        return BGSTerrainNode_GetChunkForPoint(field);
    return nullptr;
}
}   // namespace ns_BGSTerrainManager_GetChunkForPoint

// @f4 0x1407c21e0
namespace ns_BGSTerrainManager_GetNodeForPoint {
struct Object;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg2
{
	unsigned int u0;
};

unsigned int BGSTerrainNode_GetNodeForPoint(unsigned __int64, unsigned __int64, unsigned int);

unsigned int BGSTerrainManager_GetNodeForPoint(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	return BGSTerrainNode_GetNodeForPoint(v0, auiArg1, apArg2->u0);

	}
	return 0;
}
}   // namespace ns_BGSTerrainManager_GetNodeForPoint

// @f4 0x1407c2200
namespace ns_BGSTerrainManager_GetTreeBlockForPoint {
extern void* BGSTerrainNode_GetTreeBlockForPoint(void* object);

struct Object
{
    uint8_t unknown000[0x10];
    void* unknown010;
};

void* BGSTerrainManager_GetTreeBlockForPoint(Object* object)
{
    void* field = object->unknown010;
    if (field)
        return BGSTerrainNode_GetTreeBlockForPoint(field);
    return nullptr;
}
}   // namespace ns_BGSTerrainManager_GetTreeBlockForPoint

// @f4 0x1407c2220
namespace ns_BGSTerrainManager_UpdateTreeLOD_TESObjectREFR {
struct Arg1;

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
};

void BGSTerrainManager_UpdateTreeLOD_TESObjectCELL(unsigned __int64, unsigned __int64);

void BGSTerrainManager_UpdateTreeLOD_TESObjectREFR(unsigned __int64 auiArg0, Arg1* apArg1)
{
	BGSTerrainManager_UpdateTreeLOD_TESObjectCELL(auiArg0, apArg1->ub8);
}
}   // namespace ns_BGSTerrainManager_UpdateTreeLOD_TESObjectREFR

// @f4 0x1407c2240
namespace ns_BGSTerrainManager_UpdateTreeLOD_TESObjectCELL {
struct Object {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x14];
    uint32_t unk2c;
};

struct Object2 {
    float x;
    float y;
    float z;
};

struct Local {
    uint32_t unk00;
    Object2 point;
};

struct Result {
    uint8_t unk00[0x40];
    uint32_t flags;
};

extern float HALF_CELL_WIDTH_FLOAT;

void TESObjectCELL_GetWorldXandY(void* source, float* outX, float* outY);
void* BGSTerrainNode_GetNodeForPoint(void* manager, Object2* point, uint32_t flags);
void TESObjectCELL_GetDataXandY(void* source, Local* local, uint32_t* b);
void BGSTerrainManager_SetNeedsImmediateUpdate(void* obj, Local* local, uint32_t* b);

void BGSTerrainManager_UpdateTreeLOD_TESObjectCELL(Object* obj, void* source)
{
    if (!source)
        return;

    float x;
    float y;
    uint32_t b;
    Local local;

    TESObjectCELL_GetWorldXandY(source, &x, &y);

    void* manager = obj->unk10;

    x += HALF_CELL_WIDTH_FLOAT;
    y += HALF_CELL_WIDTH_FLOAT;

    local.point.x = x;
    local.point.y = y;
    local.point.z = 0.0f;

    if (!manager)
        return;

    Result* result = (Result*)BGSTerrainNode_GetNodeForPoint(manager, &local.point, obj->unk2c);
    if (!result)
        return;

    result->flags |= 0x2000;

    TESObjectCELL_GetDataXandY(source, &local, &b);
    BGSTerrainManager_SetNeedsImmediateUpdate(obj, &local, &b);
}
}   // namespace ns_BGSTerrainManager_UpdateTreeLOD_TESObjectCELL

// @f4 0x1407c2310
namespace ns_BGSTerrainManager_UpdateMultiBoundVisibility {
struct Object;
struct Localm1a8;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm1a8
{
	char pad00[0x18];
	Arg1* p18;
	char pad20[0x180];
};

struct Member160_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x160];
	Member160_Arg1 k160;
};

unsigned char BSPreCulledObjects_QEnabled();
void BSCullingProcess_ctor(void*, unsigned int);
void NiCullingProcess_SetFrustum(void*, void*);
void BGSTerrainChunk_UpdateMultiBoundVisibility(Arg1*, void*);
void BGSDistantObjectBlock_UpdateMultiBoundVisibility(Arg1*, void*);
void BSCullingProcess_dtor(void*);

void BGSTerrainManager_UpdateMultiBoundVisibility(Object* apThis, Arg1* apArg1)
{
	Localm1a8 kLocalm1a8;
	unsigned char r0 = BSPreCulledObjects_QEnabled();
	if (!(unsigned char)r0)
	{
	if (apThis->u10)
	{
	BSCullingProcess_ctor(&kLocalm1a8, 0);
	kLocalm1a8.p18 = apArg1;
	NiCullingProcess_SetFrustum(&kLocalm1a8, &apArg1->k160);
	BGSTerrainChunk_UpdateMultiBoundVisibility(apArg1, &kLocalm1a8);
	BGSDistantObjectBlock_UpdateMultiBoundVisibility(apArg1, &kLocalm1a8);
	BSCullingProcess_dtor(&kLocalm1a8);
	}
	}
}
}   // namespace ns_BGSTerrainManager_UpdateMultiBoundVisibility

// @f4 0x1407c2690
namespace ns_BGSTerrainManager_Show {
uint64_t BGSTerrainChunk_AttachWater(uint8_t);
uint64_t BSDistantObjectInstanceRenderer_QInstance();
uint64_t BGSTerrainManager_SetupActiveCullState(uint64_t);

extern uint64_t BGSTerrainManager_pActiveManager;
extern uint8_t BGSTerrainManager_bUpgradeLODTextures;

uint64_t BGSTerrainManager_Show()
{
    BGSTerrainChunk_AttachWater(1);
    const uint64_t callResult2 = BSDistantObjectInstanceRenderer_QInstance();
    *reinterpret_cast<uint8_t*>(callResult2 + 0x70) = 1;
    const uint64_t value4 = BGSTerrainManager_pActiveManager;
    if (value4 == 0) {
        BGSTerrainManager_bUpgradeLODTextures = 1;
        return callResult2;
    }
    const uint64_t callResult3 = BGSTerrainManager_SetupActiveCullState(value4);
    BGSTerrainManager_bUpgradeLODTextures = 1;
    return callResult3;
}
}   // namespace ns_BGSTerrainManager_Show

// @f4 0x1407c26d0
namespace ns_BGSTerrainManager_Hide {
class Type_145a544d8;
class Type_145a544d0;
struct Result3;

class Type_145a544d8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

class Type_145a544d0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

struct Result3
{
	char pad00[0x70];
	unsigned char u70;
};

extern Type_145a544d8* BGSTerrainManager_spLODObjectRoot;
extern Type_145a544d0* BGSTerrainManager_spLODLandRoot;
extern unsigned char BGSTerrainManager_bDegradeLODTextures;
void BGSTerrainChunk_AttachWater(unsigned int);
Result3* BSDistantObjectInstanceRenderer_QInstance();

void BGSTerrainManager_Hide()
{
	Type_145a544d8* v0 = BGSTerrainManager_spLODObjectRoot;
	if (v0)
	{
	v0->V45(1);
	}
	Type_145a544d0* v1 = BGSTerrainManager_spLODLandRoot;
	if (v1)
	{
	v1->V45(1);
	}
	BGSTerrainChunk_AttachWater(0);
	Result3* r3 = BSDistantObjectInstanceRenderer_QInstance();
	Result3* v2 = r3;
	r3->u70 = 0;
	BGSTerrainManager_bDegradeLODTextures = 1;
}
}   // namespace ns_BGSTerrainManager_Hide

// @f4 0x1407c2750
namespace ns_BGSTerrainManager_QPendingLoads {
extern uint64_t BGSTerrainManager_pUpdateManager;

bool BGSTerrainManager_QPendingLoads()
{
    const uint64_t value1 = BGSTerrainManager_pUpdateManager;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    return value2 > 0;
}
}   // namespace ns_BGSTerrainManager_QPendingLoads

// @f4 0x1407c2770
namespace ns_BGSTerrainManager_GetCurrentWorldHasLOD {
extern uint64_t tes_2;
uint64_t TES_GetWorldSpace(uint64_t);
uint64_t TESWorldSpace_GetTerrainManager(uint64_t, uint64_t);

uint8_t BGSTerrainManager_GetCurrentWorldHasLOD(void)

{
  int64_t value1;
  int64_t value2;

  value2 = TES_GetWorldSpace((uint64_t)(tes_2));
  if (value2 != 0) {
    value1 = TESWorldSpace_GetTerrainManager((uint64_t)(value2),(uint64_t)(0));
    if (value1 != 0) {
      value2 = TESWorldSpace_GetTerrainManager((uint64_t)(value2),(uint64_t)(0));
      if (*(char *)(value2 + 0x3d) != '\0') {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace ns_BGSTerrainManager_GetCurrentWorldHasLOD

// @f4 0x1407c2970
namespace ns_BGSTerrainManager_SetMapMode {
uint64_t BGSTerrainNode_LeaveMapMode(uint64_t);
uint64_t BGSTerrainNode_SetMapMode(uint64_t);

extern uint8_t BSSubIndexTriShape_bDisableSegmentedTriShapes;

void BGSTerrainManager_SetMapMode(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3d);
    if (!(value1 == 0)) {
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(arg2);
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            BSSubIndexTriShape_bDisableSegmentedTriShapes = 1;
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            BGSTerrainNode_SetMapMode(value4);
            return;
        }
        BSSubIndexTriShape_bDisableSegmentedTriShapes = 0;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        BGSTerrainNode_LeaveMapMode(value4);
        return;
    }
    return;
}
}   // namespace ns_BGSTerrainManager_SetMapMode

// @f4 0x1407c29b0
namespace ns_BGSTerrainManager_LoadMap {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void BGSTerrainNode_RefreshSettings();
unsigned __int64 BGSTerrainChunk_AllocateStaticData();
void BGSTerrainNode_LoadMapData(unsigned __int64);

void BGSTerrainManager_LoadMap(Object* apThis)
{
	BGSTerrainNode_RefreshSettings();
	unsigned __int64 r1 = BGSTerrainChunk_AllocateStaticData();
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned __int64 v1 = r1;
	BGSTerrainNode_LoadMapData(v0);
	return;
	}
}
}   // namespace ns_BGSTerrainManager_LoadMap

// @f4 0x1407c29f0
namespace ns_BGSTerrainManager_FinishAllLoads {
// The manager objects reset here.  src: reasoned name
struct Manager {
    virtual void s0();
    virtual void s1();
    virtual void Reset();   // +0x10
};

extern "C" Manager* BSTSingletonSDMBase_pinstanceS_96;
extern "C" Manager* BSTSingletonSDMBase_pinstanceS_94;
extern "C" Manager* BSTSingletonSDMBase_pinstanceS_95;

extern "C" void BSResource_IEntryDB_FlushLoads(Manager* manager, int32_t value, int32_t count);

// Resets three managers and then flushes each one.  src: reasoned name
void BGSTerrainManager_FinishAllLoads(void)
{
    BSResource_IEntryDB_FlushLoads(BSTSingletonSDMBase_pinstanceS_96, 0, 7);
    BSResource_IEntryDB_FlushLoads(BSTSingletonSDMBase_pinstanceS_94, 0, 7);
    BSResource_IEntryDB_FlushLoads(BSTSingletonSDMBase_pinstanceS_95, 0, 7);

    BSTSingletonSDMBase_pinstanceS_96->Reset();
    BSTSingletonSDMBase_pinstanceS_95->Reset();
    BSTSingletonSDMBase_pinstanceS_94->Reset();
}
}   // namespace ns_BGSTerrainManager_FinishAllLoads

// @f4 0x1407c2a60
namespace ns_BGSTerrainManager_RemoveFadeNode {
class BGSTerrainNode;

// The engine array of terrain nodes: block at 0x00, capacity at 0x08, the
// shared size bookkeeping at 0x10.
struct FadeNodeArray {
    BGSTerrainNode** data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t data0c;        // 0x0c
    BSTArrayBase base;      // 0x10
};

// The terrain manager: only the fade-node array at 0xE8 is used here.
struct BGSTerrainManager {
    uint64_t data000;  // 0x000
    uint64_t data008;  // 0x008
    uint64_t data010;  // 0x010
    uint64_t data018;  // 0x018
    uint64_t data020;  // 0x020
    uint64_t data028;  // 0x028
    uint64_t data030;  // 0x030
    uint64_t data038;  // 0x038
    uint64_t data040;  // 0x040
    uint64_t data048;  // 0x048
    uint64_t data050;  // 0x050
    uint64_t data058;  // 0x058
    uint64_t data060;  // 0x060
    uint64_t data068;  // 0x068
    uint64_t data070;  // 0x070
    uint64_t data078;  // 0x078
    uint64_t data080;  // 0x080
    uint64_t data088;  // 0x088
    uint64_t data090;  // 0x090
    uint64_t data098;  // 0x098
    uint64_t data0a0;  // 0x0a0
    uint64_t data0a8;  // 0x0a8
    uint64_t data0b0;  // 0x0b0
    uint64_t data0b8;  // 0x0b8
    uint64_t data0c0;  // 0x0c0
    uint64_t data0c8;  // 0x0c8
    uint64_t data0d0;  // 0x0d0
    uint64_t data0d8;  // 0x0d8
    uint64_t data0e0;  // 0x0e0
    FadeNodeArray FadeNodeA;  // 0x0e8

    void RemoveFadeNode(BGSTerrainNode* apNode);
};

// Removes the given node from the fade-node array, if present.
// src: PC_PDB_2019 0x1407c2a60
void BGSTerrainManager::RemoveFadeNode(BGSTerrainNode* apNode)
{
    uint32_t size = FadeNodeA.base.size;
    int found = -1;

    for (uint32_t i = 0; i < size && found == -1; ++i) {
        if (FadeNodeA.data[i] == apNode) {
            found = (int)i;
        }
    }
    if (found == -1) {
        return;
    }

    uint32_t space = size - (uint32_t)found - 1;
    uint32_t moved = 1;
    if (space < moved) {
        moved = space;
    }
    uint32_t newSize = size - moved;
    FadeNodeA.base.MoveItems(FadeNodeA.data, (uint32_t)found, newSize, moved, sizeof(BGSTerrainNode*));
    FadeNodeA.base.size--;
}
}   // namespace ns_BGSTerrainManager_RemoveFadeNode

// @f4 0x1407c2b00
namespace ns_BGSTerrainManager_RecomputeQuickCullData {
extern "C" float tanf(float);
struct CameraSettings {
    char cameraState[0x15c];
    float fieldOfView;
};
extern float DEG_TO_RAD_BGSTerrainManager;
extern CameraSettings* Main_spWorldRoot;
struct Vector3 {
    float x, y, z;
};
struct Point {
    float x, y;
    explicit Point(const Vector3& v) : x(v.x), y(v.y) {}
    Point(float xValue, float yValue) : x(xValue), y(yValue) {}
    Point& operator+=(const Point& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    Point& operator*=(float factor) {
        x *= factor;
        y *= factor;
        return *this;
    }
    Point operator+(const Point& right) const {
        Point result = *this;
        result += right;
        return result;
    }
    Point operator*(float factor) const {
        Point result = *this;
        result *= factor;
        return result;
    }
};
struct CameraRow {
    float x, y, z, w;
    Vector3 xyz() const {
        Vector3 v = {x, y, z};
        return v;
    }
};
struct NiCamera {
    char localTransform[0x70];
    CameraRow forward, up, right, position;
    char projection[0xc0];
    float nearDistance, farDistance;
};
struct FrustumFootprint {
    char bounds[0x40];
    Point nearRight, farLeft, nearLeft, farRight;
    void BGSTerrainManager_RecomputeQuickCullData(const NiCamera* camera);
};
void FrustumFootprint::BGSTerrainManager_RecomputeQuickCullData(const NiCamera* camera) {
    float nearPlane = camera->nearDistance;
    float farPlane = camera->farDistance;
    float slope = tanf(Main_spWorldRoot->fieldOfView * DEG_TO_RAD_BGSTerrainManager * 0.5f);
    const Vector3 worldPosition = camera->position.xyz();
    const Vector3 worldDirection = camera->forward.xyz();
    float nearWidth = slope * nearPlane;
    float farWidth = slope * farPlane;
    Point position(worldPosition);
    Point right(camera->right.x, camera->right.y);
    Point forward(worldDirection);
    Point nearCenter = position + forward * nearPlane;
    Point farCenter = position + forward * farPlane;
    nearRight = nearCenter + right * nearWidth;
    nearLeft = nearCenter + right * -nearWidth;
    farRight = farCenter + right * farWidth;
    farLeft = farCenter + right * -farWidth;
}
}   // namespace ns_BGSTerrainManager_RecomputeQuickCullData

// @f4 0x1407c2d50
namespace ns_BGSTerrainManager_SetCullState {
uint32_t BGSTerrainManager_SetCullState(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3a);
    if (value1 != 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x35) = value2;
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
        *reinterpret_cast<uint8_t*>(arg1 + 0x3a) = 1;
        *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
        return static_cast<uint32_t>(value4);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x35);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value2;
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x39);
    *reinterpret_cast<uint8_t*>(arg1 + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x35) = value6;
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    *reinterpret_cast<uint8_t*>(arg1 + 0x3a) = 1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    return static_cast<uint32_t>(value8);
}
}   // namespace ns_BGSTerrainManager_SetCullState

// @f4 0x1407c2d80
namespace ns_BGSTerrainManager_RestoreCullState {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned char u34;
	unsigned int u35;
	unsigned char u39;
	unsigned char u3a;
};
#pragma pack(pop)

unsigned __int64 BGSTerrainManager_SetupActiveCullState();

void BGSTerrainManager_RestoreCullState(Object* apThis)
{
	apThis->u35 = apThis->u30;
	apThis->u39 = (unsigned char)apThis->u34;
	unsigned char v0 = apThis->u34;
	unsigned __int64 r0 = BGSTerrainManager_SetupActiveCullState();
	unsigned __int64 v1 = r0;
	apThis->u3a = 0;
}
}   // namespace ns_BGSTerrainManager_RestoreCullState

// @f4 0x1407c2db0
namespace ns_BGSTerrainManager_AllotChildNodes {
// src: reasoned name; allocator state preceding a bounded allocation cursor.
struct BlockAllocatorState {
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
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    void* AllocateFixedBlock();

    uintptr_t cursor;
    uintptr_t limit;
};

// src: reasoned name; reserves one fixed-size block within the allocator bounds.
void* BlockAllocatorState::AllocateFixedBlock()
{
    void* result = 0;
    uintptr_t next = cursor + 320;
    if (next <= limit) {
        result = reinterpret_cast<void*>(cursor);
        cursor = next;
    }
    return result;
}
}   // namespace ns_BGSTerrainManager_AllotChildNodes

// @f4 0x1407c2de0
namespace ns_BGSTerrainManager_QNodeIsFromBuffer {
struct Object
{
    uint8_t unknown000[0xb8];
    uint64_t lower;
    uint8_t unknown0c0[0x8];
    uint64_t upper;
};

bool BGSTerrainManager_QNodeIsFromBuffer(const Object* object, uint64_t value)
{
    if (value >= object->lower && value < object->upper)
        return true;
    return false;
}
}   // namespace ns_BGSTerrainManager_QNodeIsFromBuffer

// @f4 0x1407c2e00
namespace ns_BGSTerrainManager_GetLODWorld {
extern void* tes_2;
extern void* TES_GetWorldSpace(void* context);
extern void* ExtraDataList_GetInteriorLODWorldSpace(void* context);
extern void* TESWorldSpace_GetParentWorld(void* object, unsigned int mode);
// src: reasoned name; selects an object's cached or fallback reference and follows its mode-1 reference.
void* ResolveEffectiveObjectReference(void* object)
{
    void* selected;
    if (!*reinterpret_cast<void**>(static_cast<char*>(tes_2) + 0x58)) {
        selected = TES_GetWorldSpace(tes_2);
    } else if (object) {
        char* state = static_cast<char*>(object);
        selected = 0;
        if (!(state[0x40] & 1))
            selected = *reinterpret_cast<void**>(state + 0xc8);
        if (!selected)
            selected = ExtraDataList_GetInteriorLODWorldSpace(*reinterpret_cast<void**>(state + 0x48));
    } else {
        return 0;
    }
    if (selected && TESWorldSpace_GetParentWorld(selected, 1))
        return TESWorldSpace_GetParentWorld(selected, 1);
    return selected;
}
}   // namespace ns_BGSTerrainManager_GetLODWorld

// @f4 0x1407c2e90
namespace ns_BGSTerrainManager_SetClipVolume {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3 &operator=(const NiPoint3 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
class NiPoint4 {
public:
    struct NiPoint4Struct {
        float x, y, z, w;
    };
    union {
        NiPoint4Struct v;
        float pt[4];
    };
    NiPoint4 &operator=(const NiPoint4 &o) {
        float d = o.v.w;
        float c = o.v.z;
        float b = o.v.y;
        float a = o.v.x;
        v.x = a;
        v.y = b;
        v.z = c;
        v.w = d;
        return *this;
    }
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
struct XMMATRIX {
    __m128 r[4];
};
static inline void XMStoreFloat3x4A(NiMatrix3 *pDestination, const XMMATRIX &M) {
    _mm_store_ps(&pDestination->entry[0].v.x, M.r[0]);
    _mm_store_ps(&pDestination->entry[1].v.x, M.r[1]);
    _mm_store_ps(&pDestination->entry[2].v.x, M.r[2]);
}
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
    float fSinAngle, fCosAngle;
    DirectX_XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    XMMATRIX M;
    __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
    M.r[0] = vTemp;
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
    M.r[1] = _mm_mul_ps(vTemp, DirectX_g_XMNegateX);
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = DirectX_g_XMIdentityR2;
    return M;
}
class NiUpdateData {
public:
    float fTime;
    void *pCamera;
    void *pReserved;
    unsigned int uiFlags;
    NiUpdateData() : fTime(0.0f), pCamera(0), pReserved(0), uiFlags(0) {}
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};
template <class T>
class NiPointer {
public:
    T *m_pObject;
    NiPointer &operator=(T *a) {
        if (m_pObject != a) {
            T *old = m_pObject;
            if (a)
                a->IncRefCount();
            m_pObject = a;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T *operator->() const { return m_pObject; }
};
class BSGeometry : public NiRefObject {
public:
    char pad[0x20];
    NiMatrix3 localRotate;    // 0x30
    NiPoint3 localTranslate;  // 0x60
    char pad1[0x34];
    NiPoint3 worldTranslate;  // 0xa0
};
class NiAVObject;
class NiDirectionalLight;
class ShadowSceneNode;
class TESObjectCELL;
class TESWorldSpace;
class ExtraDataList;
class TES;
class BSDistantObjectInstanceRenderer;

class NiAVObject : public NiRefObject {
public:
    char pad0[0x18];
    NiAVObject *parent;       // 0x28
    NiMatrix3 localRotate;    // 0x30
    NiPoint3 localTranslate;  // 0x60
    float localScale;
    char pad1[0x30];          // 0x70 world rotate
    NiPoint3 worldTranslate;  // 0xa0
};
class BSDistantObjectInstanceRenderer {
public:
    char pad[0x34];
    NiPoint3 offset;          // 0x34
    NiMatrix3 rotate;         // 0x40
};
class TESWorldSpace {
public:
    char pad[0x1c0];
    NiPoint3 lodOffset;       // 0x1c0
};
class TESObjectCELL {
public:
    char pad[0x48];
    ExtraDataList *extraList; // 0x48
};
class TES {
public:
    char pad[0x58];
    TESObjectCELL *interiorCell; // 0x58
};
class BGSPrimitive {
public:
    char pad[0xc];
    NiPoint3 vBounds;
};
class BGSTerrainManager {
public:
    char pad[0xd8];
    NiPoint3 InteriorAdjustedOffset;
    void SetClipVolume(BGSPrimitive *apVolume, const NiPoint3 &aCenter);
    static void UpdateLODLighting();
};

extern TES *tes_2;
extern NiAVObject *BGSTerrainManager_spLODRoot;
extern ShadowSceneNode *BSShaderManager_St;
extern NiPoint3 BSShaderManager_St_ClipVolume_0_x;
extern NiPoint3 BSShaderManager_St_ClipVolume_1_x;
extern NiPointer<BSGeometry> BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern const NiPoint3 NiPoint3_ZERO_2;
extern const NiMatrix3 NiMatrix3_IDENTITY;

extern TESObjectCELL *TES_GetCurrentCell(TES *self);
extern void BSShaderUtil_ClearRenderPasses(NiAVObject *apRoot);
extern float TESObjectCELL_GetNorthRotation(TESObjectCELL *self);
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern void ExtraDataList_GetInteriorLODWorldSpaceOffset(ExtraDataList const *self, NiPoint3 &arkOffset);
extern TESWorldSpace *TES_GetWorldSpace(TES const *self);
extern BSDistantObjectInstanceRenderer &BSDistantObjectInstanceRenderer_QInstance();
extern BSGeometry *BSShaderUtil_GenerateEllipsoid(NiPoint3 const &aRadius);
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);
extern void ShadowSceneNode_SetLocalSunLight(ShadowSceneNode *self, NiDirectionalLight *apLight);

// src: PC_PDB_2019 0x1407c2e90
void BGSTerrainManager::SetClipVolume(BGSPrimitive *apVolume, const NiPoint3 &aCenter) {
    if (apVolume) {
        TESObjectCELL *cell = TES_GetCurrentCell(tes_2);
        BSShaderUtil_ClearRenderPasses(BGSTerrainManager_spLODRoot);
        NiMatrix3 rot;
        XMStoreFloat3x4A(&rot, XMMatrixRotationZ(TESObjectCELL_GetNorthRotation(cell)));
        NiPoint3 offset;
        TES *tes = tes_2;
        if (tes->interiorCell) {
            ExtraDataList_GetInteriorLODWorldSpaceOffset(tes->interiorCell->extraList, offset);
        } else {
            TESWorldSpace *world = TES_GetWorldSpace(tes);
            NiPoint3 w = world->lodOffset;
            offset = -w;
        }
        BGSTerrainManager_spLODRoot->parent->localRotate = rot;
        BGSTerrainManager_spLODRoot->parent->localTranslate = offset;
        BSDistantObjectInstanceRenderer &renderer = BSDistantObjectInstanceRenderer_QInstance();
        renderer.offset = offset;
        renderer.rotate = rot;
        InteriorAdjustedOffset.x = rot.entry[0].v.x * offset.x + rot.entry[0].v.y * offset.y + rot.entry[0].v.z * offset.z;
        InteriorAdjustedOffset.y = rot.entry[1].v.x * offset.x + rot.entry[1].v.y * offset.y + rot.entry[1].v.z * offset.z;
        InteriorAdjustedOffset.z = rot.entry[2].v.x * offset.x + rot.entry[2].v.y * offset.y + rot.entry[2].v.z * offset.z;
        NiPoint3 radius = apVolume->vBounds;
        BSShaderManager_St_ClipVolume_0_x = aCenter;
        BSShaderManager_St_ClipVolume_1_x = radius;
        BSGeometry *geom = BSShaderUtil_GenerateEllipsoid(radius);
        BSShaderManager_St_spClipVolumeGeom_m_pObject = geom;
        BSShaderManager_St_spClipVolumeGeom_m_pObject->localTranslate = aCenter;
        BSShaderManager_St_spClipVolumeGeom_m_pObject->worldTranslate = aCenter;
        NiUpdateData upd;
        NiAVObject_Update(BGSTerrainManager_spLODRoot->parent, upd);
    } else {
        BSShaderManager_St_ClipVolume_0_x = NiPoint3_ZERO_2;
        BSShaderManager_St_ClipVolume_1_x = NiPoint3_ZERO_2;
        BGSTerrainManager_spLODRoot->parent->localRotate = NiMatrix3_IDENTITY;
        BGSTerrainManager_spLODRoot->parent->localTranslate = NiPoint3_ZERO_2;
        BSDistantObjectInstanceRenderer &renderer = BSDistantObjectInstanceRenderer_QInstance();
        renderer.offset = NiPoint3_ZERO_2;
        renderer.rotate = NiMatrix3_IDENTITY;
        ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, 0);
        BSShaderManager_St_spClipVolumeGeom_m_pObject = 0;
        BSShaderUtil_ClearRenderPasses(BGSTerrainManager_spLODRoot);
        NiUpdateData upd;
        NiAVObject_Update(BGSTerrainManager_spLODRoot->parent, upd);
        InteriorAdjustedOffset = NiPoint3_ZERO_2;
    }
    UpdateLODLighting();
}
}   // namespace ns_BGSTerrainManager_SetClipVolume
