// Functions of Havok/common/base/system/io/ostream/hkOStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e000
namespace ns_hkMatrix3d_getColumn {
uint8_t* hkMatrix3d_getColumn(uint8_t* base, int32_t index)
{
    return base + (int64_t)index * 32;
}
}   // namespace ns_hkMatrix3d_getColumn

// @f4 0x14174e010
namespace ns_hkSingleton_hkFileSystem_getInstance {
extern void* hkSingleton_hkFileSystem_s_instance;

void* hkSingleton_hkFileSystem_getInstance()
{
    return hkSingleton_hkFileSystem_s_instance;
}
}   // namespace ns_hkSingleton_hkFileSystem_getInstance

// @f4 0x14174e020
namespace ns_hkSimdDouble64_getReal {
struct Obj
{
    double f;
};

double hkSimdDouble64_getReal(Obj* p)
{
    return p->f;
}
}   // namespace ns_hkSimdDouble64_getReal

// @f4 0x14174e030
namespace ns_hkTransformd_getRotation {
// src: PC_PDB_2019 0x14174e030  hkRotationd const& hkTransformd::getRotation() const
struct hkTransformd_getRotation
{
    hkTransformd_getRotation();
};

hkTransformd_getRotation::hkTransformd_getRotation()
{
}
}   // namespace ns_hkTransformd_getRotation

// @f4 0x14174e040
namespace ns_hkArrayBase_unsigned_char_getSize {
// src: PC_PDB_2019 0x14174e040  int hkArrayBase<unsigned char*>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_unsigned_char_getSize

// @f4 0x14174e050
namespace ns_hkMemoryTrack_getSize {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkArray
{
    uint8_t unknown000[8];
    int unknown008;
    int unknown00c;
};

struct hkMemoryTrack
{
    int m_numBytesPerSector;
    int m_numBytesLastSector;
    int m_numBytesRead;
    int m_numSectorsUnloaded;
    hkArray m_sectors;
};

int hkMemoryTrack_getSize(const hkMemoryTrack* object)
{
    return (object->m_numSectorsUnloaded - 1 + object->m_sectors.unknown008) * object->m_numBytesPerSector + object->m_numBytesLastSector;
}
}   // namespace ns_hkMemoryTrack_getSize

// @f4 0x14174e060
namespace ns_hkTransformd_getTranslation {
// src: PC_PDB_2019 0x14174e060
class hkVector4d;
class hkTransformd {
public:
    class hkVector4d const & getTranslation() const;
};

class hkVector4d const & hkTransformd::getTranslation() const
{
    return *reinterpret_cast<class hkVector4d const*>(reinterpret_cast<const char*>(this) + 0x60);
}
}   // namespace ns_hkTransformd_getTranslation

// @f4 0x14174e070
namespace ns_hkArrayStreamWriter_isOk {
unsigned char* hkArrayStreamWriter_isOk(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hkArrayStreamWriter_isOk

// @f4 0x14174e080
namespace ns_hkMemoryTrackStreamWriter_isOk {
unsigned char* hkMemoryTrackStreamWriter_isOk(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hkMemoryTrackStreamWriter_isOk

// @f4 0x14174e090
namespace ns_hkArrayStreamWriter_nullTerminate {
struct HashSlot_141748b20;
struct HashTable_141748b20;

struct HashSlot_14174e090
{
    uint32_t value;
};

struct HashTable_14174e090
{
    uint8_t* data;
    int32_t size;
    uint32_t capacity;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    HashTable_14174e090* table;
    void* key;
};
void hkArrayUtil_reserve(HashSlot_141748b20*,void*,HashTable_141748b20*,int,int);

void hkArrayStreamWriter_nullTerminate(Container* container)
{
    HashTable_14174e090* table = container->table;
    int needed = table->size + 1;
    const int capacity = table->capacity & 0x3FFFFFFF;

    if (capacity < needed)
    {
        HashSlot_14174e090 slot;
        const int doubled = capacity + capacity;
        if (needed < doubled)
            needed = doubled;
        hkArrayUtil_reserve((HashSlot_141748b20*)&slot, container->key, (HashTable_141748b20*)table, needed, 1);
    }

    container->table->data[container->table->size] = 0;
}
}   // namespace ns_hkArrayStreamWriter_nullTerminate

// @f4 0x14174e0f0
namespace ns_hkMemoryTrackStreamWriter_seek {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemoryTrackStreamWriter_seek(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkMemoryTrackStreamWriter_seek

// @f4 0x14174e100
namespace ns_hkArrayStreamWriter_seekTellSupported {
unsigned char* hkArrayStreamWriter_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hkArrayStreamWriter_seekTellSupported

// @f4 0x14174e110
namespace ns_hkMemoryTrackStreamWriter_seekTellSupported {
unsigned char* hkMemoryTrackStreamWriter_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace ns_hkMemoryTrackStreamWriter_seekTellSupported

// @f4 0x14174e120
namespace ns_hkRefNew_hkStreamWriter_stealOwnership {
struct Object;

struct Object
{
    void* m0; // +0x0
};


void* hkRefNew_hkStreamWriter_stealOwnership(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m0 = 0;
    return value;
}
}   // namespace ns_hkRefNew_hkStreamWriter_stealOwnership

// @f4 0x14174e130
namespace ns_hkArrayStreamWriter_tell {
// src: PC_PDB_2019 0x14174e130
struct hkArrayStreamWriter_tell
{
    uint8_t pad0[0x20];   // 0x00
    int value;                // 0x20
    int get() const;
};

int hkArrayStreamWriter_tell::get() const
{
    return value;
}
}   // namespace ns_hkArrayStreamWriter_tell

// @f4 0x14174e140
namespace ns_hkMemoryTrackStreamWriter_tell {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TrackData
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

struct hkMemoryTrackStreamWriter
{
    uint8_t unknown000[0x10];
    TrackData* data;
};

int hkMemoryTrackStreamWriter_tell(const hkMemoryTrackStreamWriter* object)
{
    TrackData* data = object->data;
    uint32_t value = data->unknown00c - 1;
    value += data->unknown018;
    value *= data->unknown000;
    value += data->unknown004;
    return value;
}
}   // namespace ns_hkMemoryTrackStreamWriter_tell

// @f4 0x14174e160
namespace ns_hkRefPtr_hkStreamWriter_val {
// src: PC_PDB_2019 0x14174e160  hkRefPtr<hkStreamWriter>::val
struct hkRefPtr
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkRefPtr::val() const
{
    return ptr;
}
}   // namespace ns_hkRefPtr_hkStreamWriter_val
