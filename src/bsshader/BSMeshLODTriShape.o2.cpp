// Functions of bsshader/BSMeshLODTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <string.h>

// @f4 0x1428bcf10
namespace ns_BSMeshLODTriShape_CopyMembers {
// src: reasoned
struct Object
{
    void BSMeshLODTriShape_CopyMembers(Object* clone);

    uint8_t  unk000[0x170];
    uint32_t values[3]; // 0x170
};

void BSTriShape_CopyMembers(Object* object, Object* clone); // the base class's CopyMembers

// CopyMembers: the base part, then the three values.
void Object::BSMeshLODTriShape_CopyMembers(Object* clone)
{
    BSTriShape_CopyMembers(this, clone);
    clone->values[0] = values[0];
    clone->values[1] = values[1];
    clone->values[2] = values[2];
}
}   // namespace ns_BSMeshLODTriShape_CopyMembers

// @f4 0x1428bcf60
namespace ns_BSMeshLODTriShape_LoadBinary {
class Stream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t Read(void* buffer, size_t size);  // slot 5
    uint64_t position;  // 08
};
struct Source {
    char pad00[0x398];
    Stream* stream;  // 398
};
struct Object {
    char pad00[0x170];
    char header[0xc];  // 170
};
void BSTriShape_LoadBinary(Object* object, Source* source);

// Loads the base (BSTriShape_LoadBinary), then reads the 12-byte header at +0x170 from the source's stream.
void BSMeshLODTriShape_LoadBinary(Object* object, Source* source)
{
    BSTriShape_LoadBinary(object, source);
    Stream* stream = source->stream;
    stream->position += stream->Read(object->header, 0xC);
}
}   // namespace ns_BSMeshLODTriShape_LoadBinary

// @f4 0x1428bcfb0
namespace ns_BSMeshLODTriShape_LinkObject {
void BSTriShape_LinkObject();

void BSMeshLODTriShape_LinkObject(void)
{
    BSTriShape_LinkObject();
    return;
}
}   // namespace ns_BSMeshLODTriShape_LinkObject

// @f4 0x1428bcfc0
namespace ns_BSMeshLODTriShape_RegisterStreamables {
void BSTriShape_RegisterStreamables();

void BSMeshLODTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}
}   // namespace ns_BSMeshLODTriShape_RegisterStreamables

// @f4 0x1428bcfd0
namespace ns_BSMeshLODTriShape_SaveBinary {
struct SaveStream
{
    virtual void Open();
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void GetPosition();
    virtual void Read();
    virtual size_t Write(const void* source, size_t size);

    size_t bytesWritten;

    void WriteField(const void* source, size_t size)
    {
        bytesWritten += Write(source, size);
    }
};

struct SaveContext
{
    uint8_t serializationState[0x3a0];
    SaveStream* stream;
};

struct Position
{
    float x, y, z;
};

struct SpatialRecord
{
    uint8_t baseRecord[0x170];
    Position position;
};

void BSTriShape_SaveBinary(SpatialRecord* record, SaveContext* context);

void BSMeshLODTriShape_SaveBinary(SpatialRecord* record, SaveContext* context)
{
    BSTriShape_SaveBinary(record, context);
    context->stream->WriteField(&record->position, sizeof(record->position));
}
}   // namespace ns_BSMeshLODTriShape_SaveBinary
