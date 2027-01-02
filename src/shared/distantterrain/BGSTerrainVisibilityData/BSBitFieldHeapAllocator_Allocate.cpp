#include "f4_common.h"
#include "NewOverloads.h"

void BSBitFieldHeapAllocator_Allocate(void** self, unsigned int auiNewSize)
{
    void* old = *self;
    operator delete[](old);
    *self = 0;
    *self = new int[auiNewSize];
}
