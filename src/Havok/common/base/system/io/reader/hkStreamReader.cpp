// Functions of Havok/common/base/system/io/reader/hkStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dcf50
namespace ns_hkStreamReader_skip {
class Stream
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28(void* buffer, int count);
};

int hkStreamReader_skip(Stream* stream, int total)
{
    int remaining = total;
    if (total != 0)
    {
        uint8_t buffer[0x200];
        while (remaining != 0)
        {
            int chunk = remaining;
            if (chunk > 0x200)
                chunk = 0x200;
            int read = stream->unk28(buffer, chunk);
            if (read == 0)
                break;
            remaining -= read;
        }
    }
    return total - remaining;
}
}   // namespace ns_hkStreamReader_skip

// @f4 0x1416dcfd0
namespace ns_hkStreamReader_peek {
int hkStreamReader_peek()
{
    return 0;
}
}   // namespace ns_hkStreamReader_peek
