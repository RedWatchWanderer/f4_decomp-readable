// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "types/BGSPackageFlagOverrides.h"
#include "MemoryManager.h"

// @f4 0x140010cf0  shared/ai/BGSProcedure.h:140

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

inline void FreeMemory(void* ptr)
{
    MemoryManager::Instance().Deallocate(ptr, false);
}


class IProcedure
{
public:
    virtual ~IProcedure() {}
};

class BGSProcedureBase : public IProcedure
{
public:
    struct ParameterArray
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
        uint64_t extra;

        ~ParameterArray()
        {
            if (allocator.data != 0)
            {
                allocator.Deallocate();
                base.size = 0;
            }
            BSTArrayBase_dtor(&base);
            BSTArrayHeapAllocator_dtor(&allocator);
        }
    };

    ParameterArray Parameters;
    uint32_t uiFlags;
    BGSPackageFlagOverrides* pFlagOverrides;

    virtual ~BGSProcedureBase();
};

// src: PC_PDB_2019 0x140010cf0
BGSProcedureBase::~BGSProcedureBase()
{
    FreeMemory(pFlagOverrides);
}
