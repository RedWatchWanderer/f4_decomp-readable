// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include <intrin.h>
#include "Setting.h"
#include "BSPointerHandle.h"
#include <float.h>

// @f4 0x1400fa0a0
namespace ns_TES_GetLandNormal {
extern "C" {
extern float real_3f800000;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
}

struct Position_1400fa0a0
{
    float x;
    float y;
};

struct Point_1400fa0a0
{
    float x;
    float y;
    float z;
};

struct CellObject_1400fa0a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t unk44;
};

extern "C" {
CellObject_1400fa0a0* TES_GetGridCellCell(void* context, int gridX, int gridY, void* tag);
void* TESObjectCELL_GetLand(CellObject_1400fa0a0* cell);
bool TESObjectLAND_GetLandNormal_NiPoint3_NiPoint3_NiPoint3(void* object, Position_1400fa0a0* position, Point_1400fa0a0* point, void* tag);
}

static inline float floorFloat_1400fa0a0(float value)
{
    float whole = (float)(int)value;
    float fraction = value - whole;
    if (fraction >= 0.0f)
    {
    }
    else
    {
        whole -= real_3f800000;
    }
    return whole;
}

bool TES_GetLandNormal(void* context, Position_1400fa0a0* position, Point_1400fa0a0* point, void* tag)
{
    int gridX = (int)floorFloat_1400fa0a0(position->x) >> 12;
    int gridY = (int)floorFloat_1400fa0a0(position->y) >> 12;

    point->x = NiPoint3_ZERO_2;
    point->y = NiPoint3_ZERO_y;
    point->z = 1.0f;

    CellObject_1400fa0a0* cell = TES_GetGridCellCell(context, gridX, gridY, tag);
    if (cell != 0)
    {
        uint32_t kind = cell->unk44;
        if (kind >= 3 && kind <= 8)
        {
            void* object = TESObjectCELL_GetLand(cell);
            return TESObjectLAND_GetLandNormal_NiPoint3_NiPoint3_NiPoint3(object, position, point, tag);
        }
    }
    return false;
}
}   // namespace ns_TES_GetLandNormal

// @f4 0x1400fa190
namespace ns_TES_GetLandColor {
// addr: 0x1400fa190
// src: reasoned name (looks up the land color at a world position)

extern float real_3f800000;

extern "C" void* TES_GetGridCellCell(void* rcx, int edx, int r8d);
extern "C" void* TESObjectCELL_GetLand(void* rcx);
extern "C" bool TESObjectLAND_GetLandColor_NiPoint3_NiColorA(void* rcx, void* rdx, void* r8);

bool TES_GetLandColorAtPosition(void* arg1, float* arg2, void* arg3)
{
    float x = arg2[0];
    float one = real_3f800000;
    int xi = (int)x;
    float xf = (float)xi;
    float frac = x - xf;
    if (!(frac >= 0.0f)) {
        xf = xf - one;
    }
    int cellX = (int)xf;
    cellX = cellX >> 12;

    float y = arg2[1];
    int yi = (int)y;
    float yf = (float)yi;
    float yfrac = y - yf;
    if (!(yfrac >= 0.0f)) {
        yf = yf - one;
    }
    int cellY = (int)yf;
    cellY = cellY >> 12;

    void* result = TES_GetGridCellCell(arg1, cellX, cellY);
    if (result != 0) {
        int b = ((unsigned char*)result)[0x44];
        if (b >= 3 && b <= 8) {
            void* obj = TESObjectCELL_GetLand(result);
            return TESObjectLAND_GetLandColor_NiPoint3_NiColorA(obj, arg2, arg3);
        }
    }

    return false;
}
}   // namespace ns_TES_GetLandColor

// @f4 0x1400fa240
namespace ns_TES_GetLandGeometry {
struct BSGeometry;
struct TESObjectLAND;
struct TESObjectCELL { uint8_t pad[0x44]; uint8_t kind; };
extern "C" float real_3f800000;
extern "C" TESObjectCELL* TES_GetGridCellCell(void* self, int x, int y);
extern "C" TESObjectLAND* TESObjectCELL_GetLand(TESObjectCELL* self);
extern "C" BSGeometry* TESObjectLAND_GetGeometry_NiPoint3(TESObjectLAND* self, const NiPoint3& coord);
struct TES { uint8_t pad[312]; };

BSGeometry* TES_GetLandGeometry(TES* self, const NiPoint3& coord)
{
    float fx = coord.x;
    float tx = (float)(int)fx;
    float fracx = fx - tx;
    int ix;
    if (fracx >= 0.0f) ix = (int)tx; else ix = (int)(tx - real_3f800000);
    int cx = ix >> 12;
    float fy = coord.y;
    float ty = (float)(int)fy;
    float fracy = fy - ty;
    int iy;
    if (fracy >= 0.0f) iy = (int)ty; else iy = (int)(ty - real_3f800000);
    int cy = iy >> 12;
    TESObjectCELL* cell = TES_GetGridCellCell(self, cx, cy);
    if (!cell) goto done;
    uint32_t k = cell->kind;
    if (k < 3 || k > 8) goto done;
    TESObjectLAND* land = TESObjectCELL_GetLand(cell);
    return TESObjectLAND_GetGeometry_NiPoint3(land, coord);
done:
    return nullptr;
}
}   // namespace ns_TES_GetLandGeometry

// @f4 0x1400fa3f0
namespace ns_TES_GetLandMaterialType {
void* TES_GetLandTexture(void);
void TESLandTexture_GetHavokMaterialType(void*);

void TES_GetLandMaterialType(void)
{
    void* result = TES_GetLandTexture();
    if (result != 0)
    {
        TESLandTexture_GetHavokMaterialType(result);
    }
}
}   // namespace ns_TES_GetLandMaterialType

// @f4 0x1400fa420
namespace ns_TES_GetLandFrictionValue {
struct ValueProvider;
struct ValueProviderOwner;
extern ValueProvider* TES_GetLandTexture(ValueProviderOwner* owner);
extern float TESLandTexture_GetHavokFrictionValue(ValueProvider* provider);
extern const float real_3e99999a;

// src: reasoned name; reads the available provider or returns the shared default value.
float QueryPrimaryValueOrDefault(ValueProviderOwner* owner)
{
    ValueProvider* provider = TES_GetLandTexture(owner);
    if (provider)
        return TESLandTexture_GetHavokFrictionValue(provider);
    return real_3e99999a;
}
}   // namespace ns_TES_GetLandFrictionValue

// @f4 0x1400fa450
namespace ns_TES_GetLandRestitutionValue {
struct ValueProvider;
struct ValueProviderOwner;
extern ValueProvider* TES_GetLandTexture(ValueProviderOwner* owner);
extern float TESLandTexture_GetHavokRestitutionValue(ValueProvider* provider);
extern const float real_3e99999a;

// src: reasoned name; reads the available provider or returns the shared default value.
float QuerySecondaryValueOrDefault(ValueProviderOwner* owner)
{
    ValueProvider* provider = TES_GetLandTexture(owner);
    if (provider)
        return TESLandTexture_GetHavokRestitutionValue(provider);
    return real_3e99999a;
}
}   // namespace ns_TES_GetLandRestitutionValue

// @f4 0x1400fa880
namespace ns_TES_GetMaterialType {
struct Database_1400fa880
{
    uint64_t unk00;
};

struct Provider_1400fa880
{
    uint64_t unk00;
};

struct Instance_1400fa880
{
    Database_1400fa880* database;
};

struct GlobalManager_1400fa880
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Provider_1400fa880* provider;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Database_1400fa880* database;
};

struct QueryResult_1400fa880
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint32_t fieldA8;
    uint32_t fieldAC;
    uint64_t unkB0;
    uint64_t unkB8;
    hkReferencedObject* target;
    uint64_t typeTag;
    uint64_t padD0;
    uint64_t padD8;
};

struct LookupResult_1400fa880
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* context;
};

extern float fGetMaterialPickHeightOffset_uValue_str;
extern uint32_t uGridsToLoad_uValue_str;
extern GlobalManager_1400fa880* tes_2;

void bhkPickData_ctor_CFilter_NiPoint3_NiPoint3(QueryResult_1400fa880* result, uint32_t flags, const NiPoint3* upper, const NiPoint3* lower);
Instance_1400fa880* GridCellArray_Get(Provider_1400fa880* provider, uint32_t first, uint32_t second);
void* TESObjectCELL_Pick(Database_1400fa880* database, QueryResult_1400fa880* query);
LookupResult_1400fa880* bhkPickData_GetBody(QueryResult_1400fa880* query);
uint32_t bhkUtilFunctions_GetMaterialForShape(void* context, uint32_t value);

class TES
{
public:
    // src: PC_PDB_2019 0x1400fa880
    unsigned int GetMaterialType(const NiPoint3& arCoord);
};

unsigned int TES::GetMaterialType(const NiPoint3& center)
{
    uint32_t result = 0;
    NiPoint3 corners[2];
    QueryResult_1400fa880 query;

    corners[1].x = center.x;
    corners[1].y = center.y;
    corners[1].z = center.z - fGetMaterialPickHeightOffset_uValue_str;
    corners[0].x = center.x;
    corners[0].y = center.y;
    corners[0].z = center.z + fGetMaterialPickHeightOffset_uValue_str;

    bhkPickData_ctor_CFilter_NiPoint3_NiPoint3(&query, 0x60000, &corners[0], &corners[1]);

    GlobalManager_1400fa880* manager = tes_2;
    query.typeTag = 0x20006;

    Database_1400fa880* database = manager->database;
    if (!database)
    {
        uint32_t count = uGridsToLoad_uValue_str >> 1;
        Instance_1400fa880* instance = GridCellArray_Get(manager->provider, count, count);
        database = instance->database;
    }
    if (database)
    {
        if (TESObjectCELL_Pick(database, &query))
        {
            LookupResult_1400fa880* lookup = bhkPickData_GetBody(&query);
            result = bhkUtilFunctions_GetMaterialForShape(lookup->context, query.fieldA8);
        }
    }

    hkReferencedObject* target = query.target;
    if (target)
        target->removeReference();

    return result;
}
}   // namespace ns_TES_GetMaterialType

// @f4 0x1400fa9b0
namespace ns_TES_GetMaterial {
int TES_GetMaterialType(void* a);
int BGSMaterialType_GetMaterialFromID(int value);

int TES_GetMaterial(void* a)
{
    int value = TES_GetMaterialType(a);
    if (value != 0)
    {
        return BGSMaterialType_GetMaterialFromID(value);
    }
    return 0;
}
}   // namespace ns_TES_GetMaterial

// @f4 0x1400faa70
namespace ns_TES_PreCloneMove {
extern "C" {
int32_t Actor_GetDesiredProcessLevel(void* object);
void Actor_ChangeProcessLevel_bool_bool_bool(void* object, void** result, uint32_t first, uint32_t second);
}

// src: reasoned name
void ProcessType41ObjectWithLowCount(void*, uint8_t* object)
{
    if (object) {
        uint8_t* typedObject = object[0x1a] == 0x41 ? object : 0;
        if (typedObject && Actor_GetDesiredProcessLevel(typedObject) <= 1) {
            void* result;
            Actor_ChangeProcessLevel_bool_bool_bool(typedObject, &result, 0, 0);
        }
    }
}
}   // namespace ns_TES_PreCloneMove

// @f4 0x1400faac0
namespace ns_TES_AttachModel {
// src: PC_PDB_2019 0x1400faac0

class NiAVObject;
class NiNode;
class TESObjectCELL;
class Actor;

class TESForm {
public:
    virtual void TESFormSlot000();
    virtual void TESFormSlot001();
    virtual void TESFormSlot002();
    virtual void TESFormSlot003();
    virtual void TESFormSlot004();
    virtual void TESFormSlot005();
    virtual void TESFormSlot006();
    virtual void TESFormSlot007();
    virtual void TESFormSlot008();
    virtual void TESFormSlot009();
    virtual void TESFormSlot00a();
    virtual void TESFormSlot00b();
    virtual void TESFormSlot00c();
    virtual void TESFormSlot00d();
    virtual void TESFormSlot00e();
    virtual void TESFormSlot00f();
    virtual void TESFormSlot010();
    virtual void TESFormSlot011();
    virtual void TESFormSlot012();
    virtual void TESFormSlot013();
    virtual void TESFormSlot014();
    virtual void TESFormSlot015();
    virtual void TESFormSlot016();
    virtual void TESFormSlot017();
    virtual void TESFormSlot018();
    virtual void TESFormSlot019();
    virtual void TESFormSlot01a();
    virtual void TESFormSlot01b();
    virtual void TESFormSlot01c();
    virtual void TESFormSlot01d();
    virtual void TESFormSlot01e();
    virtual void TESFormSlot01f();
    virtual void TESFormSlot020();
    virtual void TESFormSlot021();
    virtual void TESFormSlot022();
    virtual void TESFormSlot023();
    virtual void TESFormSlot024();
    virtual void TESFormSlot025();
    virtual void TESFormSlot026();
    virtual void TESFormSlot027();
    virtual void TESFormSlot028();
    virtual void TESFormSlot029();
    virtual void TESFormSlot02a();
    virtual void TESFormSlot02b();
    virtual void TESFormSlot02c();
    virtual void TESFormSlot02d();
    virtual void TESFormSlot02e();
    virtual void TESFormSlot02f();
    virtual void TESFormSlot030();
    virtual void TESFormSlot031();
    virtual void TESFormSlot032();
    virtual void TESFormSlot033();
    virtual void TESFormSlot034();
    virtual void TESFormSlot035();
    virtual void TESFormSlot036();
    virtual void TESFormSlot037();
    virtual void TESFormSlot038();
    virtual void TESFormSlot039();
    virtual void TESFormSlot03a();
    virtual void TESFormSlot03b();
    virtual void TESFormSlot03c();
    virtual void TESFormSlot03d();
    virtual void TESFormSlot03e();
    virtual void TESFormSlot03f();
    virtual void TESFormSlot040();
    virtual void TESFormSlot041();
    virtual void TESFormSlot042();
    virtual void TESFormSlot043();
    virtual void TESFormSlot044();
    virtual void TESFormSlot045();
    virtual void TESFormSlot046();
    virtual void TESFormSlot047();
    virtual void TESFormSlot048();
    virtual void TESFormSlot049();
    virtual void TESFormSlot04a();
    virtual void TESFormSlot04b();
    virtual void TESFormSlot04c();
    virtual void TESFormSlot04d();
    virtual void TESFormSlot04e();
    virtual void TESFormSlot04f();
    virtual void TESFormSlot050();
    virtual void TESFormSlot051();
    virtual void TESFormSlot052();
    virtual void TESFormSlot053();
    virtual void TESFormSlot054();
    virtual void TESFormSlot055();
    virtual void TESFormSlot056();
    virtual void TESFormSlot057();
    virtual void TESFormSlot058();
    virtual void TESFormSlot059();
    virtual void TESFormSlot05a();
    virtual void TESFormSlot05b();
    virtual void TESFormSlot05c();
    virtual void TESFormSlot05d();
    virtual void TESFormSlot05e();
    virtual void TESFormSlot05f();
    virtual void TESFormSlot060();
    virtual void TESFormSlot061();
    virtual void TESFormSlot062();
    virtual void TESFormSlot063();
    virtual void TESFormSlot064();
    virtual void TESFormSlot065();
    virtual void TESFormSlot066();
    virtual void TESFormSlot067();
    virtual void TESFormSlot068();
    virtual void TESFormSlot069();
    virtual void TESFormSlot06a();
    virtual void TESFormSlot06b();
    virtual void TESFormSlot06c();
    virtual void TESFormSlot06d();
    virtual void TESFormSlot06e();
    virtual void TESFormSlot06f();
    virtual void TESFormSlot070();
    virtual void TESFormSlot071();
    virtual void TESFormSlot072();
    virtual void TESFormSlot073();
    virtual void TESFormSlot074();
    virtual void TESFormSlot075();
    virtual void TESFormSlot076();
    virtual void TESFormSlot077();
    virtual void TESFormSlot078();
    virtual void TESFormSlot079();
    virtual void TESFormSlot07a();
    virtual void TESFormSlot07b();
    virtual void TESFormSlot07c();
    virtual void TESFormSlot07d();
    virtual void TESFormSlot07e();
    virtual void TESFormSlot07f();
    virtual void TESFormSlot080();
    virtual void TESFormSlot081();
    virtual void TESFormSlot082();
    virtual void TESFormSlot083();
    virtual void TESFormSlot084();
    virtual void TESFormSlot085();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void TESObjectREFRSlot087();
    virtual void TESObjectREFRSlot088();
    virtual void TESObjectREFRSlot089();
    virtual void TESObjectREFRSlot08a();
    virtual void TESObjectREFRSlot08b();
    virtual void TESObjectREFRSlot08c();
    virtual void TESObjectREFRSlot08d();
    virtual void TESObjectREFRSlot08e();
    virtual void TESObjectREFRSlot08f();
    virtual void TESObjectREFRSlot090();
    virtual void TESObjectREFRSlot091();
    virtual void TESObjectREFRSlot092();
    virtual void TESObjectREFRSlot093();
    virtual void TESObjectREFRSlot094();
    virtual void TESObjectREFRSlot095();
    virtual void TESObjectREFRSlot096();
    virtual void TESObjectREFRSlot097();
    virtual void TESObjectREFRSlot098();
    virtual void TESObjectREFRSlot099();
    virtual void TESObjectREFRSlot09a();
    virtual void TESObjectREFRSlot09b();
    virtual void TESObjectREFRSlot09c();
    virtual void TESObjectREFRSlot09d();
    virtual void TESObjectREFRSlot09e();
    virtual void TESObjectREFRSlot09f();
    virtual void TESObjectREFRSlot0a0();
    virtual void TESObjectREFRSlot0a1();
    virtual void TESObjectREFRSlot0a2();
    virtual void TESObjectREFRSlot0a3();
    virtual void TESObjectREFRSlot0a4();
    virtual void TESObjectREFRSlot0a5();
    virtual void TESObjectREFRSlot0a6();
    virtual void TESObjectREFRSlot0a7();
    virtual void TESObjectREFRSlot0a8();
    virtual void TESObjectREFRSlot0a9();
    virtual void TESObjectREFRSlot0aa();
    virtual void TESObjectREFRSlot0ab();
    virtual void TESObjectREFRSlot0ac();
    virtual void TESObjectREFRSlot0ad();
    virtual void TESObjectREFRSlot0ae();
    virtual void TESObjectREFRSlot0af();
    virtual void TESObjectREFRSlot0b0();
    virtual void TESObjectREFRSlot0b1();
    virtual void TESObjectREFRSlot0b2();
    virtual void TESObjectREFRSlot0b3();
    virtual void TESObjectREFRSlot0b4();
    virtual void TESObjectREFRSlot0b5();
    virtual void TESObjectREFRSlot0b6();
    virtual void TESObjectREFRSlot0b7();
    virtual void TESObjectREFRSlot0b8();
    virtual void TESObjectREFRSlot0b9();
    virtual void TESObjectREFRSlot0ba();
    virtual void TESObjectREFRSlot0bb();
    virtual void TESObjectREFRSlot0bc();
    virtual void TESObjectREFRSlot0bd();
    virtual void TESObjectREFRSlot0be();
    virtual void TESObjectREFRSlot0bf();
    virtual void TESObjectREFRSlot0c0();
    virtual void TESObjectREFRSlot0c1();
    virtual void TESObjectREFRSlot0c2();
    virtual void TESObjectREFRSlot0c3();
    virtual void TESObjectREFRSlot0c4();
    virtual void TESObjectREFRSlot0c5();
    virtual void TESObjectREFRSlot0c6();
    virtual void TESObjectREFRSlot0c7();
    virtual void TESObjectREFRSlot0c8();
    virtual void TESObjectREFRSlot0c9();
    virtual void TESObjectREFRSlot0ca();
    virtual void TESObjectREFRSlot0cb();
    virtual void TESObjectREFRSlot0cc();
    virtual void TESObjectREFRSlot0cd();
    virtual void TESObjectREFRSlot0ce();
    virtual void TESObjectREFRSlot0cf();
    virtual void TESObjectREFRSlot0d0();
    virtual void TESObjectREFRSlot0d1();
    virtual void TESObjectREFRSlot0d2();
    virtual void TESObjectREFRSlot0d3();
    virtual void TESObjectREFRSlot0d4();
    virtual void TESObjectREFRSlot0d5();
    virtual void TESObjectREFRSlot0d6();
    virtual void TESObjectREFRSlot0d7();
    virtual void TESObjectREFRSlot0d8();
    virtual void TESObjectREFRSlot0d9();
    virtual void TESObjectREFRSlot0da();
    virtual void TESObjectREFRSlot0db();
    virtual void TESObjectREFRSlot0dc();
    virtual void TESObjectREFRSlot0dd();
    virtual void TESObjectREFRSlot0de();
    virtual void TESObjectREFRSlot0df();
    virtual void TESObjectREFRSlot0e0();
    virtual void TESObjectREFRSlot0e1();
    virtual void TESObjectREFRSlot0e2();
    virtual void TESObjectREFRSlot0e3();
    virtual void TESObjectREFRSlot0e4();
    virtual void TESObjectREFRSlot0e5();
    virtual void TESObjectREFRSlot0e6();
    virtual void TESObjectREFRSlot0e7();
    virtual void TESObjectREFRSlot0e8();
    virtual void TESObjectREFRSlot0e9();
    virtual void TESObjectREFRSlot0ea();
    virtual void TESObjectREFRSlot0eb();
    virtual void TESObjectREFRSlot0ec();
    virtual void TESObjectREFRSlot0ed();
    virtual void TESObjectREFRSlot0ee();
    virtual void TESObjectREFRSlot0ef();
    virtual void TESObjectREFRSlot0f0();
    virtual void TESObjectREFRSlot0f1();
    virtual void TESObjectREFRSlot0f2();
    virtual void TESObjectREFRSlot0f3();
    virtual void TESObjectREFRSlot0f4();
    virtual void TESObjectREFRSlot0f5();
    virtual void TESObjectREFRSlot0f6();
    virtual void TESObjectREFRSlot0f7();
    virtual void TESObjectREFRSlot0f8();
    virtual void TESObjectREFRSlot0f9();
    virtual void TESObjectREFRSlot0fa();
    virtual void Reset3D();

    char pad08[0x10 - 0x08];
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInFileFlags;
    uint8_t cFormType;

    uint8_t GetFormType() const { return cFormType; }
};

struct NiPoint3A : NiPoint3 {
    float w;
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESForm* pObjectReference;
    char pad28[8];
};

struct LOADED_REF_DATA {
    char pad00[0x20];
    uint8_t cFlags;

    bool GetFlag2() const { return (cFlags >> 1) & 1; }
};

class TESObjectREFR : public TESForm {
public:
    virtual NiAVObject* Get3D() const;
    void Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks);
    void UpdateReference3D();
    bool QUnderwater();
    void AddLight();
    bool TESObjectREFR_IsProceduralWater();
    bool IsLODWater() { return TESObjectREFR_IsProceduralWater(); }
    static bool RemoveMasterParticleAddonNodes(NiNode* apNode);
    static bool AddMasterParticleAddonNodes(NiNode* apNode, bool abOnlyIfRequested);

    bool HasLoadedFlag2() const { return pLoadedData ? pLoadedData->GetFlag2() : false; }
    TESForm* GetObjectReference() const { return data.pObjectReference; }
    bool IsUnderwaterFlagSet() const { return (iFormFlags >> 24) & 1; }

    char pad20[0xb8 - 0x20];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
};

class TESObjectLIGH : public TESForm {
public:
    void FixGravity(const NiPoint3& arAngle);
};

class Actor : public TESObjectREFR {
public:
    void ClearCached3DData();
};

class ProcessLists {
public:
    void NotifyActorLoaded(Actor* apActor) const;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

class NiNode {
public:
    virtual void NiNodeSlot000();
    virtual void NiNodeSlot001();
    virtual void NiNodeSlot002();
    virtual void NiNodeSlot003();
    virtual void NiNodeSlot004();
    virtual void NiNodeSlot005();
    virtual void NiNodeSlot006();
    virtual void NiNodeSlot007();
    virtual void NiNodeSlot008();
    virtual void NiNodeSlot009();
    virtual void NiNodeSlot00a();
    virtual void NiNodeSlot00b();
    virtual void NiNodeSlot00c();
    virtual void NiNodeSlot00d();
    virtual void NiNodeSlot00e();
    virtual void NiNodeSlot00f();
    virtual void NiNodeSlot010();
    virtual void NiNodeSlot011();
    virtual void NiNodeSlot012();
    virtual void NiNodeSlot013();
    virtual void NiNodeSlot014();
    virtual void NiNodeSlot015();
    virtual void NiNodeSlot016();
    virtual void NiNodeSlot017();
    virtual void NiNodeSlot018();
    virtual void NiNodeSlot019();
    virtual void NiNodeSlot01a();
    virtual void NiNodeSlot01b();
    virtual void NiNodeSlot01c();
    virtual void NiNodeSlot01d();
    virtual void NiNodeSlot01e();
    virtual void NiNodeSlot01f();
    virtual void NiNodeSlot020();
    virtual void NiNodeSlot021();
    virtual void NiNodeSlot022();
    virtual void NiNodeSlot023();
    virtual void NiNodeSlot024();
    virtual void NiNodeSlot025();
    virtual void NiNodeSlot026();
    virtual void NiNodeSlot027();
    virtual void NiNodeSlot028();
    virtual void NiNodeSlot029();
    virtual void NiNodeSlot02a();
    virtual void NiNodeSlot02b();
    virtual void NiNodeSlot02c();
    virtual void NiNodeSlot02d();
    virtual void NiNodeSlot02e();
    virtual void NiNodeSlot02f();
    virtual void NiNodeSlot030();
    virtual void NiNodeSlot031();
    virtual void NiNodeSlot032();
    virtual void NiNodeSlot033();
    virtual void NiNodeSlot034();
    virtual void NiNodeSlot035();
    virtual void NiNodeSlot036();
    virtual void NiNodeSlot037();
    virtual void NiNodeSlot038();
    virtual void NiNodeSlot039();
    virtual void NiNodeSlot03a();
    virtual void NiNodeSlot03b();
    virtual void NiNodeSlot03c();
    virtual void DetachChild(NiAVObject* apChild);
};

class NiAVObject {
public:
    char pad00[0x28];
    NiNode* m_pkParent;
};

class TESObjectCELL : public TESForm {
public:
    NiNode* Load3D();
    void AttachReference3D(TESObjectREFR* apRef, bool abFadeIn, bool abQueueCellSort);

    char pad20[0x44 - 0x20];
    uint8_t cCellState;
};

class QueuedReference {
public:
    virtual void QueuedReferenceSlot000();
    virtual void QueuedReferenceSlot001();
    virtual void QueuedReferenceSlot002();
    virtual void QueuedReferenceSlot003();
    virtual void QueuedReferenceSlot004();
    virtual void QueuedReferenceSlot005();
    virtual void QueuedReferenceSlot006();
    virtual void QueuedReferenceSlot007();
    virtual void QueuedReferenceSlot008();
    virtual void QueuedReferenceSlot009();
    virtual void QueuedReferenceSlot00a();
    virtual void QueuedReferenceSlot00b();
    virtual void QueuedReferenceSlot00c();
    virtual void QueuedReferenceSlot00d();
    virtual void QueuedReferenceSlot00e();
    virtual void QueuedReferenceSlot00f();
    virtual void QueuedReferenceSlot010();
    virtual void QueuedReferenceSlot011();
    virtual void QueuedReferenceSlot012();
    virtual void QueuedReferenceSlot013();
    virtual void QueuedReferenceSlot014();
    virtual void QueuedReferenceSlot015();
    virtual void QueuedReferenceSlot016();
    virtual void QueuedReferenceSlot017();
    virtual void QueuedReferenceSlot018();
    virtual void QueuedReferenceSlot019();
    virtual void FinishAttach();

    char pad08[0x310 - 0x08];
    NiAVObject* spCloned3D;
};

class TES {
public:
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueuedReference, bool abMoved, NiAVObject* ap3D);
    void CleanTemp3D(TESObjectREFR* apRef);
    bool CanAttach3D(TESObjectREFR* apRef);
    void TES_PreCloneMove(TESObjectREFR* apRef);
    void PreCloneMove(TESObjectREFR* apRef) { TES_PreCloneMove(apRef); }
};

void TES::AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueuedReference, bool abMoved, NiAVObject* ap3D)
{
    if (!apRef)
        return;
    CleanTemp3D(apRef);
    uint8_t eBaseType = apRef->GetObjectReference()->GetFormType();
    if (CanAttach3D(apRef)) {
        if (!abMoved)
            PreCloneMove(apRef);
        NiAVObject* p3D;
        if (apQueuedReference && (p3D = apQueuedReference->spCloned3D) != 0) {
            if (!apRef->TESObjectREFR::Get3D())
                apRef->Set3DSimple(p3D, false);
        } else {
            p3D = ap3D;
            if (!p3D)
                p3D = apRef->Load3D(false);
        }
        if (apQueuedReference)
            apQueuedReference->FinishAttach();
        if (p3D) {
            if (eBaseType == 0x2e) {
                if (p3D->m_pkParent)
                    p3D->m_pkParent->DetachChild(p3D);
            } else {
                apCell->Load3D();
                if (!apRef->IsLODWater()) {
                    apRef->UpdateReference3D();
                    apCell->AttachReference3D(apRef, false, true);
                }
                if (apRef->IsUnderwaterFlagSet() && apRef->QUnderwater())
                    TESObjectREFR::RemoveMasterParticleAddonNodes((NiNode*)p3D);
                else if (apRef->HasLoadedFlag2() && apCell && apCell->cCellState == 8)
                    TESObjectREFR::AddMasterParticleAddonNodes((NiNode*)p3D, false);
                apRef->AddLight();
                if (eBaseType == 0x22)
                    ((TESObjectLIGH*)apRef->GetObjectReference())->FixGravity(apRef->data.Angle);
            }
        }
        Actor* pActor = apRef->GetFormType() == 0x41 ? (Actor*)apRef : 0;
        if (pActor) {
            pActor->Reset3D();
            pActor->ClearCached3DData();
            BSTSingletonSDMBase_pinstanceS_15->NotifyActorLoaded(pActor);
        }
    } else if (apQueuedReference && apQueuedReference->spCloned3D) {
        if (!abMoved)
            PreCloneMove(apRef);
        if (!apRef->TESObjectREFR::Get3D())
            apRef->Set3DSimple(apQueuedReference->spCloned3D, false);
    }
}
}   // namespace ns_TES_AttachModel

// @f4 0x1400face0
namespace ns_TES_CleanTemp3D {
struct NiAVObject_X;
class TESObjectREFR;

struct Node3D {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void Notify(Node3D* n);
};

struct Loaded3D {
    char pad[0x28];
    Node3D* node;
};

class TESObjectREFR {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual void d107();
    virtual void d108();
    virtual void d109();
    virtual void d110();
    virtual void d111();
    virtual void d112();
    virtual void d113();
    virtual void d114();
    virtual void d115();
    virtual void d116();
    virtual void d117();
    virtual void d118();
    virtual void d119();
    virtual void d120();
    virtual void d121();
    virtual void d122();
    virtual void d123();
    virtual void d124();
    virtual void d125();
    virtual void d126();
    virtual void d127();
    virtual void d128();
    virtual void d129();
    virtual void d130();
    virtual void d131();
    virtual void d132();
    virtual void d133();
    virtual void d134();
    virtual void d135();
    virtual void d136();
    virtual void d137();
    virtual void d138();
    virtual void d139();
    virtual Loaded3D* GetLoadedData();
    bool HasTemp3D();
};

bool TESObjectREFR_GetVisibleDistant(TESObjectREFR* ref);
void TESObjectREFR_Set3DSimple(TESObjectREFR* ref, int a, bool b);
void TESObjectREFR_SetHasTemp3D(TESObjectREFR* ref, int a);

void TES_CleanTemp3D(void* self, TESObjectREFR* ref)
{
    if (TESObjectREFR_GetVisibleDistant(ref) && ref->GetLoadedData() && ref->HasTemp3D()) {
        Loaded3D* data = ref->GetLoadedData();
        Node3D* node = data->node;
        if (node) {
            node->Notify((Node3D*)ref->GetLoadedData());
        }
        TESObjectREFR_Set3DSimple(ref, 0, true);
        TESObjectREFR_SetHasTemp3D(ref, 0);
    }
}
}   // namespace ns_TES_CleanTemp3D

// @f4 0x1400fad80
namespace ns_TES_UpdateGridLights {
// src: PC_PDB_2019 0x1400fad80

class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
class TESWorldSpace;

struct GridCell
{
    class TESObjectCELL* pCell;   // +0x00
};

class GridCellArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
};

class TESObjectCELL
{
public:
    void AttachLights(bool abAttach);

    uint64_t unk000;   // +0x00
    uint64_t unk008;   // +0x08
    uint64_t unk010;   // +0x10
    uint64_t unk018;   // +0x18
    uint64_t unk020;   // +0x20
    uint64_t unk028;   // +0x28
    uint64_t unk030;   // +0x30
    uint64_t unk038;   // +0x38
    uint32_t unk040;   // +0x40
    uint8_t  unk044;   // +0x44
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

class TES
{
public:
    void UpdateGridLights();

    uint64_t unk000;                              // +0x000
    uint64_t unk008;                              // +0x008
    GridDistantArray* pGridDistantA;              // +0x010
    GridCellArray* pGridCellA;                    // +0x018
    NiNode* pObjRoot;                             // +0x020
    NiNode* pLODLandRoot;                         // +0x028
    NiNode* pObjLODWaterRoot;                     // +0x030
    NiDirectionalLight* pObjLight;                // +0x038
    NiFogProperty* pObjFog;                       // +0x040
    int iCurrentGridX;                            // +0x048
    int iCurrentGridY;                            // +0x04C
    int iCurrentQueuedX;                          // +0x050
    int iCurrentQueuedY;                          // +0x054
    TESObjectCELL* pInteriorCell;                 // +0x058
    TESObjectCELL** pInteriorBuffer;              // +0x060
    TESObjectCELL** pExteriorBuffer;              // +0x068
    unsigned int iTempInteriorBufferSize;         // +0x070
    unsigned int iTempExteriorBufferSize;         // +0x074
    int iSaveGridX;                               // +0x078
    int iSaveGridY;                               // +0x07C
    void (*pfnTACCallbackFunc)();                 // +0x080
    void* pTACCallbackData;                       // +0x088
    TESRegion* pTACRegionFilter;                  // +0x090
    Sky* pSky;                                    // +0x098
    BSSimpleList<ImageSpaceModifierInstance*> listActiveImageSpaceModifiers;   // +0x0A0
    unsigned int iTotalToLoad;                    // +0x0B0
    unsigned int iLoaded;                         // +0x0B4
    unsigned __int64 CellCaptureStartTime;        // +0x0B8
    bool bDisablePercentageUpdate;                // +0x0C0
    bool bShowLANDborders;                        // +0x0C1
    bool bFadeWhenLoading;                        // +0x0C2
    bool bForceUpdateMultiBoundExterior;          // +0x0C3
    bool bCollisionBoxes;                         // +0x0C4
    bool bRunningCellTests;                       // +0x0C5
    bool bRunningCellTests2;                      // +0x0C6
    bool bRunningGraphicsTests;                   // +0x0C7
    bool bRunningCellListGraphicsTests;           // +0x0C8
    bool bRunningSubmergedObjectTest;             // +0x0C9
    bool bAllowUnusedPurge;                       // +0x0CA
    float fCell_delta_x;                          // +0x0CC
    float fCell_delta_y;                          // +0x0D0
    TESWorldSpace* pWorldSpace;                   // +0x0D8
};

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

void TES::UpdateGridLights()
{
    for (unsigned int x = 0; x < uGridsToLoad.uValue.u; ++x)
    {
        for (unsigned int y = 0; y < uGridsToLoad.uValue.u; ++y)
        {
            TESObjectCELL* pCell = pGridCellA->Get(x, y)->pCell;
            if (pCell && pCell->unk044 == 8)
                pCell->AttachLights(true);
        }
    }

    if (pWorldSpace)
    {
        TESObjectCELL* pSkyCell = pWorldSpace->GetSkyCell();
        if (pSkyCell && pSkyCell->unk044 == 8)
            pSkyCell->AttachLights(true);
    }
}
}   // namespace ns_TES_UpdateGridLights

// @f4 0x1400fae30
namespace ns_TES_GetWaterHeight {
class TESObjectREFR;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bool GetWaterHeight(const NiPoint3& arPos, float& afWaterHeight, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apWaterRef);
    float GetExteriorWaterHeight();
    void GetDataXandY(int& aiX, int& aiY) const;
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arPos) const;
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;

    char pad000[0x1a8];
    float fLODWaterHeight;  // 0x1a8 src: reasoned name (the world's water height when no cell is loaded there)
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    float GetWaterHeight(const NiPoint3& arPos);

    char pad00[0x58];
    TESObjectCELL* pInteriorCell;  // 0x58
    char pad60[0x78];
    TESWorldSpace* pWorldSpace;    // 0xd8
};

// src: PC_PDB_2019 0x1400fae30
float TES::GetWaterHeight(const NiPoint3& arPos)
{
    float fwaterHeight;
    float fexteriorHeight = -FLT_MAX;
    if (pWorldSpace)
    {
        if (pInteriorCell)
        {
            pInteriorCell->GetWaterHeight(arPos, fwaterHeight, 0);
            return fwaterHeight;
        }
        TESObjectCELL* pCell = pWorldSpace->GetCellFromWorldCoord(arPos);
        if (pCell)
        {
            fexteriorHeight = pCell->GetExteriorWaterHeight();
            short sX;
            short sY;
            {
                int x;
                int y;
                pCell->GetDataXandY(x, y);
                sX = (short)x;
                sY = (short)y;
            }
            // look for water in the 3x3 block of cells around this one
            float fheight = 0.0f;
            for (short i = sX - 1; i < sX + 2; ++i)
            {
                for (short j = sY - 1; j < sY + 2; ++j)
                {
                    TESObjectCELL* pNeighbor = pWorldSpace->GetCellFromKey((i << 16) | (unsigned short)j);
                    if (pNeighbor && pNeighbor != pCell && pNeighbor->GetWaterHeight(arPos, fheight, 0))
                        return fheight;
                }
            }
        }
        else
        {
            return pWorldSpace->fLODWaterHeight;
        }
    }
    return fexteriorHeight;
}
}   // namespace ns_TES_GetWaterHeight
