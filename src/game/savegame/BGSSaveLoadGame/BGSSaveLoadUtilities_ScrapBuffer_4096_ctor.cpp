#include "f4_common.h"
#include "types/ScrapHeap.h"
#include "MemoryManager.h"

namespace BGSSaveLoadUtilities
{
    template <unsigned int SIZE>
    class ScrapBuffer
    {
    public:
        ScrapBuffer(unsigned int auiSize);

        char InternalBuffer[SIZE];
        char* pBuffer;
    };

    // src: PC_PDB_2019 0x140ce20c0
    template <>
    ScrapBuffer<4096>::ScrapBuffer(unsigned int auiSize)
    {
        if (auiSize > 4096)
            pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiSize, 8));
        else
            pBuffer = InternalBuffer;
    }
}
