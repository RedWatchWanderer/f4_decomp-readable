// Functions of Umbra/PortalCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1429121e0
namespace ns_Umbra_PortalCuller_execute {
extern "C" bool Umbra_PortalCuller_init(void* culler, bool second, bool first, void* extra, int32_t value);
extern "C" void Umbra_PortalCuller_traverse(void* culler);

namespace Umbra
{

struct QueryContext
{
    uint8_t unk00[0x34];
    uint32_t result;
};

struct ImpOcclusionBuffer
{
    uint8_t unk000[0x590];
    uint8_t* buffer;
};

struct QueryOutput
{
    uint8_t unk00[0x30];
    ImpOcclusionBuffer* occlusionBuffer;
    uint8_t* secondaryBuffer;
    float secondaryDepth;
};

struct DepthBufferState
{
    QueryContext* context;
    uint8_t* buffer;
    float maxDepth;
    bool readOnly;
    uint8_t unk18[0x30];

    inline void clear()
    {
        uint8_t* end = buffer + 0x4000;
        for (uint8_t* p = buffer; p < end; p += 0x400)
            memset(p, 0, 0x400);
        maxDepth = 0.0f;
    }

    inline void setBuffer(uint8_t* ptr, bool isReadOnly)
    {
        readOnly = isReadOnly;
        buffer = ptr;
    }

    inline void setMaxDepth(float depth)
    {
        maxDepth = depth;
    }
};

class PortalCuller
{
public:
    uint32_t execute(QueryOutput* output, bool first, bool second, void* extra, int32_t value);

    QueryContext* m_context;
    void* m_stackAlloc;
    QueryOutput* m_output;
    uint8_t m_unk18[0x178];
    DepthBufferState m_writeBuffer;
    DepthBufferState m_readBuffer;
};

// src: reasoned (Umbra::PortalCuller entry point invoked at 0x1428b56eb after constructing PortalCuller; sibling of Umbra::PortalCuller::freeCellBuffer at 0x142914b90)
uint32_t PortalCuller::execute(QueryOutput* output, bool first, bool second, void* extra, int32_t value)
{
    m_output = output;
    if (output->occlusionBuffer)
    {
        uint8_t* buffer = output->occlusionBuffer->buffer;
        m_writeBuffer.readOnly = false;
        m_writeBuffer.buffer = buffer;
        m_writeBuffer.clear();
    }

    m_readBuffer.setBuffer(m_output->secondaryBuffer, true);
    m_readBuffer.setMaxDepth(m_output->secondaryDepth);

    if (Umbra_PortalCuller_init(this, second, first, extra, value))
        Umbra_PortalCuller_traverse(this);

    return m_context->result;
}

}
}   // namespace ns_Umbra_PortalCuller_execute
