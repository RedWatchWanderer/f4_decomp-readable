#include "f4_common.h"
#include <pshpack4.h>

struct Entry
{
    uint32_t iParentIndex;
    uint64_t unknown004;
};

#include <poppack.h>

struct Object
{
    Entry* pBuffer;
};

void BSTArray_ConstructDefaultItems_BSProceduralGeometry(Object* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint64_t elementIndex = aiStartIndex;
    Entry* ploc = object->pBuffer + elementIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        uint64_t zero = 0;
        do
        {
            if (ploc != nullptr)
            {
                ploc->iParentIndex = 0xffffffff;
                ploc->unknown004 = zero;
            }
            ++ploc;
        } while (--remaining != 0);
    }
}
