// Functions of Havok/common/base/system/io/reader/hkStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dcf50
class hkStreamReader
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual int read(void* buffer, int count);
};

int hkStreamReader_skip(hkStreamReader* stream, int total)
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
            int read = stream->read(buffer, chunk);
            if (read == 0)
                break;
            remaining -= read;
        }
    }
    return total - remaining;
}

// @f4 0x1416dcfd0
int hkStreamReader_peek()
{
    return 0;
}
