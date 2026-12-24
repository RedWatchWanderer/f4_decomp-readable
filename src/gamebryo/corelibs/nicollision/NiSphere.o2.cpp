// Functions of gamebryo/corelibs/nicollision/NiSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141c026b0
namespace ns_NiSphere_LoadBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct Record {
    char unknown000[0xc];
    uint32_t value;

    void NiSphere_LoadBinary(File* file);
};

void NiPoint3_LoadBinary_NiStream(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiSphere_LoadBinary(File* file)
{
    NiPoint3_LoadBinary_NiStream(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_NiSphere_LoadBinary

// @f4 0x141c02700
namespace ns_NiSphere_SaveBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct Record {
    char unknown000[0xc];
    uint32_t value;

    void NiSphere_SaveBinary(File* file);
};

void NiPoint3_SaveBinary_NiStream(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiSphere_SaveBinary(File* file)
{
    NiPoint3_SaveBinary_NiStream(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_NiSphere_SaveBinary
