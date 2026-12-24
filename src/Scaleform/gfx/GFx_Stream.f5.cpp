// Functions of Scaleform/gfx/GFx_Stream in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422fa590
namespace ns_Scaleform_GFx_Stream_PopulateBuffer {
struct StreamSource
{
    virtual int32_t unk00() = 0;
    virtual int32_t unk08() = 0;
    virtual int32_t unk10() = 0;
    virtual int32_t unk18() = 0;
    virtual int32_t unk20() = 0;
    virtual int32_t unk28() = 0;
    virtual int32_t unk30() = 0;
    virtual int32_t unk38() = 0;
    virtual int32_t unk40() = 0;
    virtual int32_t unk48() = 0;
    virtual int32_t read(void* dest, int32_t count) = 0;
};

struct BufferedStream
{
    uint8_t unk00[0x20];
    StreamSource* source;
    uint8_t unk28[0x24];
    uint32_t begin;
    uint32_t end;
    uint32_t offset;
    bool flag;
    uint8_t unk59[7];
    uint8_t* buffer;
    uint32_t capacity;
    uint8_t inlineBuffer[0x200];
};

bool Scaleform_GFx_Stream_PopulateBuffer(BufferedStream* self, int32_t requested)
{
    BufferedStream* stream = self;

    if (self->end == 0)
    {
        StreamSource* initialSource = stream->source;
        if (initialSource != nullptr)
        {
            int32_t value = initialSource->unk20();
            stream->flag = false;
            stream->offset = value;
        }
    }

    if (stream->begin < stream->end)
    {
        memmove(stream->buffer, stream->buffer + stream->begin, stream->end - stream->begin);
        stream->end -= stream->begin;
        stream->begin = 0;
    }
    else
    {
        stream->begin = 0;
        stream->end = 0;
    }

    StreamSource* source = stream->source;
    if (source != nullptr)
    {
        int32_t space = (int32_t)(stream->capacity - stream->end);
        int32_t read = source->read(stream->buffer + stream->end, space);
        if (read < space)
        {
            if (read > 0)
            {
                stream->end += read;
                stream->offset += read;
            }
            memset(stream->buffer + stream->end, 0, stream->capacity - stream->end);
            int32_t available = (int32_t)(stream->end - stream->begin);
            bool enough = requested <= available;
            if (available < requested)
                stream->end = stream->begin + requested;
            return enough;
        }
        stream->end += read;
        stream->offset += read;
        return true;
    }
    else
    {
        stream->buffer = stream->inlineBuffer;
        stream->capacity = 0x200;
        memset(stream->inlineBuffer, 0, 0x200);
        stream->begin = 0;
        stream->end = stream->capacity;
        stream->offset += stream->capacity;
        return false;
    }
}
}   // namespace ns_Scaleform_GFx_Stream_PopulateBuffer
