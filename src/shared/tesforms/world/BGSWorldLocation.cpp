// Functions of shared/tesforms/world/BGSWorldLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "NiPoint3.h"

// @f4 0x140390c00
namespace ns_BGSWorldLocation_ctor_BSPathingLocation {
uint64_t BSPathingLocation_GetCell(uint64_t);
uint64_t PathingCell_GetParentSpace(uint64_t);

uint64_t BGSWorldLocation_ctor_BSPathingLocation(uint64_t self, uint64_t arPathingLocation)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arPathingLocation);
    *reinterpret_cast<uint32_t*>(self) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arPathingLocation + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arPathingLocation + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value5;
    const uint64_t callResult1 = BSPathingLocation_GetCell(arPathingLocation);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(callResult1);
    if (!(value8 == 0)) {
        const uint64_t callResult2 = BSPathingLocation_GetCell(arPathingLocation);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(callResult2);
        const uint64_t callResult3 = PathingCell_GetParentSpace(value10);
        *reinterpret_cast<uint64_t*>(self + 0x10) = callResult3;
        return self;
    }
    *reinterpret_cast<uint64_t*>(self + 0x10) = 0;
    return self;
}
}   // namespace ns_BGSWorldLocation_ctor_BSPathingLocation

// @f4 0x140390c70
namespace ns_BGSWorldLocation_GetCell {
// addr: 0x140390c70
// src: PC_PDB_2019 0x140390c70
// src: public symbol name, PC_PDB_2019 0x140390c70

// BGSWorldLocation::GetCell

class TESObjectCELL;

class TESForm
{
public:
    unsigned char pad00[0x1a];
    unsigned char cFormType;  // +0x1a

    int GetFormType() const { return cFormType; }
};

class TESWorldSpace : public TESForm
{
public:
    TESObjectCELL* TESWorldSpace_GetCellFromKey(unsigned int auiKey) const;
};


inline int FastFloor(float afValue)
{
    float fWhole = static_cast<float>(static_cast<int>(afValue));
    if (!(afValue - fWhole >= 0.0f))
        fWhole -= 1.0f;
    return static_cast<int>(fWhole);
}

class LocalBGSWorldLocation
{
public:
    NiPoint3 Point;   // +0x00
    TESForm* pSpace;  // +0x10

    TESObjectCELL* BGSWorldLocation_GetCell() const;
};

TESObjectCELL* LocalBGSWorldLocation::BGSWorldLocation_GetCell() const
{
    if (pSpace != nullptr)
    {
        int iType = pSpace->GetFormType();
        if (iType == 0x3f)
            return reinterpret_cast<TESObjectCELL*>(pSpace);
        if (iType == 0x4a)
        {
            int iX = FastFloor(Point.x) >> 12;
            int iY = FastFloor(Point.y) >> 12;
            return static_cast<TESWorldSpace*>(pSpace)->TESWorldSpace_GetCellFromKey((iX << 16) | (iY & 0xffff));
        }
    }
    return nullptr;
}
}   // namespace ns_BGSWorldLocation_GetCell

// @f4 0x140390d00
namespace ns_BGSWorldLocation_GetCellOrWorld {
struct Node {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Holder {
    uint8_t unk00[0x10];
    Node* node;
};

extern "C" bool BGSWorldLocation_GetCellOrWorld(Holder* self, Node** outA, Node** outB)
{
    Node* node = self->node;
    if (node == nullptr) {
        return false;
    }
    uint32_t type = node->type;
    if (type == 0x4A) {
        *outB = node;
        *outA = nullptr;
        return true;
    }
    if (type == 0x3F) {
        *outA = node;
        *outB = nullptr;
        return true;
    }
    return false;
}
}   // namespace ns_BGSWorldLocation_GetCellOrWorld

// @f4 0x140390d40
namespace ns_BGSWorldLocation_IsLocationLoaded {
uint64_t BGSWorldLocation_GetCell();
uint64_t TES_IsCellLoaded(uint64_t, uint64_t, uint32_t);

extern uint64_t tes_2;

uint64_t BGSWorldLocation_IsLocationLoaded()
{
    const uint64_t callResult1 = BGSWorldLocation_GetCell();
    if (!(callResult1 != 0)) {
        return callResult1;
    }
    const uint64_t value2 = tes_2;
    return TES_IsCellLoaded(value2, callResult1, 0);
}
}   // namespace ns_BGSWorldLocation_IsLocationLoaded

// @f4 0x140390d70
namespace ns_BGSWorldLocation_IsLocationAttached {
uint64_t BGSWorldLocation_GetCell();
uint64_t TES_IsCellLoaded(uint64_t, uint64_t, uint8_t);

extern uint64_t tes_2;

uint64_t BGSWorldLocation_IsLocationAttached()
{
    const uint64_t callResult1 = BGSWorldLocation_GetCell();
    if (!(callResult1 != 0)) {
        return callResult1;
    }
    const uint64_t value2 = tes_2;
    return TES_IsCellLoaded(value2, callResult1, 1);
}
}   // namespace ns_BGSWorldLocation_IsLocationAttached

// @f4 0x140390da0
namespace ns_BGSWorldLocation_GetDistanceSquared {
struct SpacePosition
{
    float x;
    float y;
    float z;
    uint32_t unk0C;
    void* space;

    float BGSWorldLocation_GetDistanceSquared(const SpacePosition& other) const;
};

// Squared distance to another position in the same space; FLT_MAX across spaces.
float SpacePosition::BGSWorldLocation_GetDistanceSquared(const SpacePosition& other) const
{
    if (space != other.space)
        return FLT_MAX;
    float dx = other.x - x;
    float dy = other.y - y;
    float dz = other.z - z;
    return dx * dx + dy * dy + dz * dz;
}
}   // namespace ns_BGSWorldLocation_GetDistanceSquared

// @f4 0x140390e40
namespace ns_BGSWorldLocation_GetModifiedDistanceSquared {
struct Vec3
{
    float x, y, z;
};

struct Position
{
    float x, y, z;
    float pad0c;
    void* cell;             // 0x10
};

extern float real_7f7fffff;

float BGSWorldLocation_GetModifiedDistanceSquared(const Position* a, const Position* b, const Vec3* scale)
{
    if (a->cell != b->cell)
        return real_7f7fffff;
    float dx = (b->x - a->x) * scale->x;
    float dy = (b->y - a->y) * scale->y;
    float dz = (b->z - a->z) * scale->z;
    return dx * dx + dy * dy + dz * dz;
}
}   // namespace ns_BGSWorldLocation_GetModifiedDistanceSquared

// @f4 0x140390f00
namespace ns_BGSWorldLocation_SaveGame {
struct Buffer {
    uint8_t pad0[0x8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Vec3Holder {
    float x;
    float y;
    float z;
    uint32_t unused;
    void* next;
};

void BGSSaveGameBuffer_ExpandBuffer(Buffer*, uint32_t);
void BGSSaveGameBuffer_SaveFormID_TESForm(Buffer*, void*, int);

void BGSWorldLocation_SaveGame(Vec3Holder* src, Buffer* buf)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;
    uint32_t newSize = buf->size + 12;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    float* dst = (float*)(buf->data + buf->size);
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    buf->size = newSize;
    BGSSaveGameBuffer_SaveFormID_TESForm(buf, src->next, 0);
}
}   // namespace ns_BGSWorldLocation_SaveGame

// @f4 0x140390fa0
namespace ns_BGSWorldLocation_LoadGame {
// BGSWorldLocation_LoadGame: loads the record from a save buffer: reads its first 12 bytes, then a form
// id; keeps the form only when it is of type 0x4A, or of type 0x3F with bit 0 of its flags
// set.

struct SavedForm
{
    unsigned char pad00[0x1a];
    unsigned char formType;
    unsigned char pad1b[0x25];
    unsigned char flags;
};

struct SaveBuffer
{
    void BGSLoadGameBuffer_LoadDataEndian(void* a_data, unsigned int a_size, unsigned int a_elementSize);
    void BGSLoadGameBuffer_LoadFormID(unsigned int* a_formID);
};

SavedForm* TESForm_GetFormByNumericID(unsigned int a_formID);

struct SavedFormRecord
{
    void BGSWorldLocation_LoadGame(SaveBuffer* a_buffer);

    unsigned char data[0x10];
    SavedForm* form;
};

void SavedFormRecord::BGSWorldLocation_LoadGame(SaveBuffer* a_buffer)
{
    a_buffer->BGSLoadGameBuffer_LoadDataEndian(this, 12, 4);
    unsigned int formID = 0;
    a_buffer->BGSLoadGameBuffer_LoadFormID(&formID);
    SavedForm* loaded = TESForm_GetFormByNumericID(formID);
    form = loaded;
    if (loaded) {
        unsigned int type = loaded->formType;
        switch (type) {
        case 0x3f:
            if (loaded->flags & 1) {
                return;
            }
            break;
        case 0x4a:
            return;
        }
        form = 0;
    }
}
}   // namespace ns_BGSWorldLocation_LoadGame

// @f4 0x140391070
namespace ns_BGSWorldLocation_lambda_af3b3b26_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSWorldLocation_lambda_af3b3b26_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSWorldLocation_lambda_af3b3b26_operator_call

// @f4 0x140391140
namespace ns_BGSWorldLocation_lambda_255b5994_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSWorldLocation_lambda_255b5994_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSWorldLocation_lambda_255b5994_operator_call

// @f4 0x140391160
namespace ns_BGSWorldLocation_lambda_255b5994_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSWorldLocation_lambda_255b5994_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSWorldLocation_lambda_255b5994_helper_func_cdecl

// @f4 0x1429cb100
namespace ns_init_BGSWorldLocation_INVALID {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float BGSWorldLocation_INVALID;
extern float BGSWorldLocation_INVALID_Point_y;
extern float BGSWorldLocation_INVALID_Point_z;

void init_BGSWorldLocation_INVALID()
{
    BGSWorldLocation_INVALID = NiPoint3_ZERO;
    BGSWorldLocation_INVALID_Point_y = NiPoint3_ZERO_y;
    BGSWorldLocation_INVALID_Point_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_BGSWorldLocation_INVALID

// @f4 0x1429cb140
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWorldLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWorldLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWorldLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWorldLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWorldLocation

// @f4 0x1429cb150
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWorldLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWorldLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWorldLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWorldLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWorldLocation

// @f4 0x1429cb160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWorldLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWorldLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWorldLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWorldLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWorldLocation

// @f4 0x142b68670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWorldLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWorldLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWorldLocation

// @f4 0x142b68680
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWorldLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWorldLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWorldLocation

// @f4 0x142b68690
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWorldLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWorldLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWorldLocation
