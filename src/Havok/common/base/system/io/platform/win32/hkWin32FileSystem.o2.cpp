// Functions of Havok/common/base/system/io/platform/win32/hkWin32FileSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dcfe0
namespace ns_hkWin32FileSystem_openReader {
struct Data {
    void* payload;
    uint32_t unk08;
    int32_t code;
    uint8_t unk10[0x80];
};

struct Context;
struct Object;

struct Container {
    Object* object;
};

class Manager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* data, uint32_t code);
};

extern Manager hkContainerTempAllocator_s_alloc;

void hkStringBuf_ctor_char(Data* data, void* source);
void s_convertFileNameToNative_hkWin32FileSystem(Data* data);
void* hkStdioStreamReader_open(void* ptr);
Object* hkFileSystem_handleFlags(Context* context, void* allocated, uint32_t flags);

Container* hkWin32FileSystem_openReader(Context* context, Container* container, void* source, uint32_t flags)
{
    Data data;
    hkStringBuf_ctor_char(&data, source);
    s_convertFileNameToNative_hkWin32FileSystem(&data);
    Object* object = hkFileSystem_handleFlags(context, hkStdioStreamReader_open(data.payload), flags & 0xFFFFFFFEu);
    int32_t code = data.code;
    data.unk08 = 0;
    container->object = object;
    if (code >= 0)
    {
        Manager* manager = &hkContainerTempAllocator_s_alloc;
        manager->unk20(data.payload, static_cast<uint32_t>(code) & 0x3fffffffu);
    }
    return container;
}
}   // namespace ns_hkWin32FileSystem_openReader
