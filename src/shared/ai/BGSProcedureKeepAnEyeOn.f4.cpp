// Functions of shared/ai/BGSProcedureKeepAnEyeOn in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1406e80d0
namespace ns_BSTDerivedCreator_BGSProcedureKeepAnEyeOn_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList
{
    UnkList() { unk18 = false; }

    UnkArray unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    UnkList unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureKeepAnEyeOn : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureKeepAnEyeOn();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureKeepAnEyeOn_IProcedure_Create()
{
    return new BGSProcedureKeepAnEyeOn();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureKeepAnEyeOn_IProcedure_Create
