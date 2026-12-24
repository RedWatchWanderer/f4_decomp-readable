// Functions of shared/ai/BGSAIWorldLocationPointRadius in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1400080c0
namespace ns_BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

class TESWorldSpace;

// src: PC_PDB_2019 (TESObjectCELL; only the fields used here)
class TESObjectCELL
{
public:
    enum { CF_INTERIOR = 1 };

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    char m_formData[0x40];      // 00 (TESForm, TESFullName and the grass locks)
    uint16_t sCellFlags;        // 40
    char m_cellData[0x86];      // 42
    TESWorldSpace* pWorldSpace; // C8
};

class IAIWorldLocation;

// src: reasoned name: the registered creator of a world-location type (BSTDerivedCreator, a factory entry)
class IAIWorldLocationCreator
{
public:
    virtual ~IAIWorldLocationCreator();
    virtual IAIWorldLocation* Create() const;
};

extern IAIWorldLocationCreator* BGSAIWorldLocationPointRadius_LocFactory;   // creator registered for BGSAIWorldLocationPointRadius

// src: PC_PDB_2019 (BGSAIWorldLocationPointRadius, Shared/AI/BGSAIWorldLocationPointRadius.h)
class BGSAIWorldLocationPointRadius
{
public:
    static BGSAIWorldLocationPointRadius* Allocate(const NiPoint3& arPoint, TESObjectCELL* apParentCell,
                                                   TESWorldSpace* apWorldSpace, float afRadius);

    void* m_vtable;                 // 00
    NiPoint3 Point;                 // 08
    TESObjectCELL* pParentCell;     // 18
    TESWorldSpace* pWorldSpace;     // 20
    float fRadius;                  // 28
    float fOrientation;             // 2C
    bool bShouldOrient;             // 30
    bool bPreferSoftPathing;        // 31
};

// src: PC_PDB_2019 0x1400080c0
BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius::Allocate(const NiPoint3& arPoint, TESObjectCELL* apParentCell,
                                                                       TESWorldSpace* apWorldSpace, float afRadius)
{
    BGSAIWorldLocationPointRadius* pLocation = (BGSAIWorldLocationPointRadius*)BGSAIWorldLocationPointRadius_LocFactory->Create();
    bool bTooSmall = afRadius < 25.0f;
    pLocation->Point = arPoint;
    pLocation->pParentCell = apParentCell;
    pLocation->pWorldSpace = apWorldSpace;
    pLocation->fRadius = bTooSmall ? 100.0f : afRadius;
    pLocation->bShouldOrient = false;
    pLocation->bPreferSoftPathing = bTooSmall;
    if (apParentCell) {
        pLocation->pWorldSpace = apWorldSpace ? apWorldSpace : apParentCell->GetWorldSpace();
        pLocation->pParentCell = apParentCell->IsInterior() ? apParentCell : 0;
    }
    return pLocation;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float

// @f4 0x140008180
namespace ns_BGSAIWorldLocationPointRadius_SaveGame {
// src: RTTI; the class whose virtual slot 24 this is.
class BGSAIWorldLocationPointRadius
{
public:
    virtual ~BGSAIWorldLocationPointRadius();

    float     unk08;    // 08
    float     unk0c;    // 0c
    float     unk10;    // 10
    uint32_t  unk14;    // 14
    void*     unk18;    // 18
    void*     unk20;    // 20
    float     unk28;    // 28
    float     unk2c;    // 2c
    uint8_t   unk30;    // 30
    uint8_t   unk31;    // 31
};

void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(void* writer, const void* value, bool flag);
void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

// The writer the game serialises through: a buffer that grows on demand.
struct Writer
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t used;      // 14
};

inline void WriterFloat(Writer* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterByte(Writer* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterVector(Writer* writer, float x, float y, float z)
{
    uint32_t end = writer->used + 12;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    float* at = (float*)&writer->data[writer->used];
    at[0] = x;
    at[1] = y;
    at[2] = z;
    writer->used = end;
}

void BGSAIWorldLocationPointRadius_SaveGame(BGSAIWorldLocationPointRadius* location, Writer* writer)
{
    float x = location->unk08;
    float y = location->unk0c;
    float z = location->unk10;
    WriterVector(writer, x, y, z);

    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, location->unk18, false);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, location->unk20, false);

    WriterFloat(writer, location->unk28);
    WriterFloat(writer, location->unk2c);
    WriterByte(writer, location->unk30);
    WriterByte(writer, location->unk31);
}
}   // namespace ns_BGSAIWorldLocationPointRadius_SaveGame

// @f4 0x1400082d0
namespace ns_BGSAIWorldLocationPointRadius_LoadGame {
class TESObjectCELL : public TESForm
{
public:
    virtual ~TESObjectCELL();
};

class TESWorldSpace : public TESForm
{
public:
    virtual ~TESWorldSpace();
};

struct Reader;

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

// What the loader fills in for a cell reference.
struct CellLoadData
{
    uint64_t        unk00;
    uint32_t        unk08;
    uint32_t        unk0c;
    uint32_t        unk10;
    uint32_t        unk14;
    TESObjectCELL*  cell;        // 18
    TESWorldSpace*  worldSpace;  // 20
    uint32_t        unk28;
    uint32_t        unk2c;
    uint8_t         unk30;
    uint8_t         unk31;
};

void BGSAIWorldLocationPointRadius_LoadGame(CellLoadData* data, Reader* reader)
{
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk08, 12, 4);

    data->cell = dynamic_cast<TESObjectCELL*>(ReadForm(reader));
    data->worldSpace = dynamic_cast<TESWorldSpace*>(ReadForm(reader));

    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk28, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk2c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk30, 1, 1);
    return BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk31, 1, 1);
}
}   // namespace ns_BGSAIWorldLocationPointRadius_LoadGame

// @f4 0x1400083e0
namespace ns_BGSAIWorldLocationPointRadius_InitLoadGame {
// BGSAIWorldLocationPointRadius virtual slot 26: empty implementation, returns immediately.
void BGSAIWorldLocationPointRadius_InitLoadGame() {
}
}   // namespace ns_BGSAIWorldLocationPointRadius_InitLoadGame

// @f4 0x1400083f0
namespace ns_lambda_b0fd01f3_ctor {
// Copies a 32-bit value from source to destination and returns the destination.
uint32_t* lambda_b0fd01f3_ctor(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}
}   // namespace ns_lambda_b0fd01f3_ctor

// @f4 0x140008400
namespace ns_lambda_b0fd01f3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b0fd01f3_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_b0fd01f3_operator_call

// @f4 0x140008480
namespace ns_lambda_75535eee_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_75535eee_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_75535eee_operator_call

// @f4 0x140008550
namespace ns_lambda_36fae11d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36fae11d_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_36fae11d_operator_call

// @f4 0x1400085a0
namespace ns_lambda_36fae11d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36fae11d_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_36fae11d_helper_func_cdecl

// @f4 0x140008620
namespace ns_lambda_dbda1aec_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_dbda1aec_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_dbda1aec_operator_call

// @f4 0x140008640
namespace ns_lambda_dbda1aec_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_dbda1aec_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_dbda1aec_helper_func_cdecl

// @f4 0x140008670
namespace ns_BGSLoadGameBuffer_LoadFormID_TESWorldSpace {
class TESWorldSpace : public TESForm {
};

bool BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: reasoned name (reads a form ID and resolves it to a worldspace)
bool ReadWorldSpace(void* stream, TESWorldSpace** worldSpace)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(stream, &formID);
    *worldSpace = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESWorldSpace

// @f4 0x1400086d0
namespace ns_BGSSaveGameBuffer_SaveSimpleData_float {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t requiredCapacity);

// src: byte-buffer append routine
void AppendFloat(void* buffer, float value)
{
    uint8_t* self = static_cast<uint8_t*>(buffer);
    uint32_t& size = *reinterpret_cast<uint32_t*>(self + 0x14);
    const uint32_t end = size + 4;

    if (end > *reinterpret_cast<uint32_t*>(self + 0x10))
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);

    const uint32_t offset = size;
    uint8_t* data = *reinterpret_cast<uint8_t**>(self + 0x08);
    *reinterpret_cast<float*>(data + offset) = value;
    size = end;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_float

// @f4 0x140008780
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPointRadius {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPointRadius(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPointRadius

// @f4 0x1400087e0
namespace ns_BGSAIWorldLocationPointRadius_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationPointRadius_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_scalar_deleting_dtor

// @f4 0x140008860
namespace ns_BGSAIWorldLocationPointRadius_GetRadius {
// BGSAIWorldLocationPointRadius_GetRadius: float getter at offset 0x28.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    float value;
};
float BGSAIWorldLocationPointRadius_GetRadius(Self* self) { return self->value; }
}   // namespace ns_BGSAIWorldLocationPointRadius_GetRadius

// @f4 0x140008870
namespace ns_BGSWorldLocation_GetSpace {
struct Object
{
    uint8_t unk00[0x10];
    uint64_t value; // 0x10
};

// Returns the 64-bit field at offset 0x10.
uint64_t BGSWorldLocation_GetSpace(const Object* object)
{
    return object->value;
}
}   // namespace ns_BGSWorldLocation_GetSpace

// @f4 0x140008880
namespace ns_TESObjectCELL_GetWorldSpace {
struct AIWorldLocation  // src: field offsets from the executable
{
    uint8_t pad00[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    void* linkedLocation;
};

// TESObjectCELL_GetWorldSpace: return the linked location unless the disabled bit is set.
void* TESObjectCELL_GetWorldSpace(AIWorldLocation* self)
{
    if (self->flags & 1)
        return nullptr;
    return self->linkedLocation;
}
}   // namespace ns_TESObjectCELL_GetWorldSpace

// @f4 0x1400088a0
namespace ns_BGSLoadGameBuffer_LoadData_float_u_int {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_float_u_int(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_float_u_int

// @f4 0x1400088b0
namespace ns_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_QType {
extern uint8_t BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName[];

// Returns the address of a static object.
void* BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_QType()
{
    return BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_QType

// @f4 0x1400088c0
namespace ns_BGSSaveGameBuffer_SaveData_float_u_int_u_int {
struct ByteBuffer
{
    void* vtable;
    unsigned char* bytes;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t requiredCapacity);
void BGSSaveGameBuffer_SaveDataEndian(ByteBuffer* buffer, const void* source, uint32_t byteCount,
                   uint32_t elementSize, uint32_t writeFlags);

void BGSSaveGameBuffer_SaveData_float_u_int_u_int(ByteBuffer* buffer, const float& source, uint32_t byteCount, uint32_t writeFlags)
{
    if (byteCount == sizeof(float))
    {
        const float value = source;
        const uint32_t newSize = buffer->size + byteCount;
        if (newSize > buffer->capacity)
            BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
        *reinterpret_cast<float __unaligned*>(buffer->bytes + buffer->size) = value;
        buffer->size = newSize;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(buffer, &source, byteCount, sizeof(float), writeFlags);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_float_u_int_u_int
