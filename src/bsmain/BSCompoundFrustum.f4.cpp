// Functions of bsmain/BSCompoundFrustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141cf28f0  bsmain/BSCompoundFrustum.cpp:1010
struct ExpressionToken
{
    int32_t op;
    int32_t trueTarget;
    int32_t falseTarget;
};

struct ExpressionTokenArray
{
    ExpressionToken* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0C;
    int32_t iSize;

    ExpressionToken& operator[](uint32_t index) { return pBuffer[index]; }
};

struct ScratchBuffer;
void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchBuffer* buffer, size_t size, size_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScratchBuffer* buffer);

struct ScratchBuffer
{
    void* pPtr;
    ScratchBuffer(size_t size, size_t alignment) { MemoryManager_AutoScrapBuffer_ctor_uint64(this, size, alignment); }
    ~ScratchBuffer() { MemoryManager_AutoScrapBuffer_dtor(this); }
};

extern __declspec(thread) int32_t etMemContextS;
bool BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(ExpressionTokenArray* array, int32_t newSize);

struct AllocationContextScope
{
    int32_t previous;
    AllocationContextScope(int32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~AllocationContextScope() { etMemContextS = previous; }
};

struct BSCompoundFrustum
{
    void* kPlanes_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    ExpressionTokenArray kFunctionOperators;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t kViewFrustum_m_Pad;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t pCamera;
    uint64_t pCPUFeatures;
    uint32_t iFreePlane;
    int32_t iFreeOp;
    int32_t iFirstOp;
    uint8_t bSkipViewFrustum;
    bool bPrethreaded;

    void BSCompoundFrustum_PrethreadOpList();
};

void BSCompoundFrustum::BSCompoundFrustum_PrethreadOpList()
{
    AllocationContextScope context(0x18);

    if (!bPrethreaded && iFreeOp > 0)
    {
        int32_t trueIndex = iFreeOp + 1;
        int32_t falseIndex = iFreeOp + 2;
        if (iFreeOp + 3 >= kFunctionOperators.iSize)
        {
            BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(&kFunctionOperators, kFunctionOperators.iSize + 10);
        }

        kFunctionOperators[iFreeOp].op = 1;
        kFunctionOperators[iFreeOp + 1].op = 2;
        kFunctionOperators[iFreeOp + 2].op = 3;

        int32_t halfCount = iFreeOp / 2;
        ScratchBuffer buffer(static_cast<size_t>(3 * halfCount) * sizeof(int32_t), 8);

        int32_t* pgroupStack = static_cast<int32_t*>(buffer.pPtr);
        int32_t* groupEnds = pgroupStack + halfCount;
        int32_t* groupIds = groupEnds + halfCount;

        int32_t nextGroup = 1;
        pgroupStack[0] = 0;
        int32_t depth = 0;

        for (int32_t i = 0; i < iFreeOp + 1; ++i)
        {
            switch (kFunctionOperators[i].op)
            {
            case 1:
                groupEnds[0] = i;
                if (depth != 0)
                {
                    iFreeOp = 0;
                    return;
                }
                break;
            case 4:
            case 5:
                ++depth;
                pgroupStack[depth] = nextGroup++;
                break;
            case 6:
                groupEnds[pgroupStack[depth]] = i;
                --depth;
                break;
            case 7:
            case 8:
                ++i;
                break;
            }
        }

        memset(pgroupStack, 0, halfCount * sizeof(int32_t));
        pgroupStack[0] = 0;
        groupIds[0] = 0;

        bool hasLeaf = false;
        int32_t nextGroupId = 1;
        int32_t opDepth = 0;

        for (int32_t i = 0; i < iFreeOp + 1; ++i)
        {
            int32_t op = kFunctionOperators[i].op;
            switch (op)
            {
            case 1:
                kFunctionOperators[i].trueTarget = trueIndex;
                kFunctionOperators[i].falseTarget = falseIndex;
                break;
            case 6:
                --opDepth;
                switch (pgroupStack[opDepth])
                {
                case 0:
                    kFunctionOperators[i].trueTarget = i + 1;
                    kFunctionOperators[i].falseTarget = i + 1;
                    break;
                case 4:
                    kFunctionOperators[i].trueTarget = i + 1;
                    kFunctionOperators[i].falseTarget = groupEnds[groupIds[opDepth]];
                    break;
                case 5:
                    kFunctionOperators[i].trueTarget = groupEnds[groupIds[opDepth]];
                    kFunctionOperators[i].falseTarget = i + 1;
                    break;
                }
                break;
            case 7:
            case 8:
                if (!hasLeaf)
                {
                    iFirstOp = i;
                    hasLeaf = true;
                }
                switch (pgroupStack[opDepth])
                {
                case 0:
                    kFunctionOperators[i].trueTarget = iFreeOp;
                    kFunctionOperators[i].falseTarget = iFreeOp;
                    break;
                case 4:
                    kFunctionOperators[i].trueTarget = i + 2;
                    kFunctionOperators[i].falseTarget = groupEnds[groupIds[opDepth]];
                    break;
                case 5:
                    kFunctionOperators[i].trueTarget = groupEnds[groupIds[opDepth]];
                    kFunctionOperators[i].falseTarget = i + 2;
                    break;
                }
                ++i;
                break;
            case 4:
            case 5:
                pgroupStack[opDepth + 1] = op;
                groupIds[opDepth + 1] = nextGroupId++;
                ++opDepth;
                kFunctionOperators[i].trueTarget = i + 1;
                kFunctionOperators[i].falseTarget = i + 1;
                break;
            }
        }

        if (!hasLeaf)
        {
            iFirstOp = trueIndex;
            bPrethreaded = true;
            return;
        }

        for (int32_t i = iFirstOp; i < iFreeOp; ++i)
        {
            int32_t op = kFunctionOperators[i].op;
            if (op == 7 || op == 8)
            {
                bool done = false;
                while (!done)
                {
                    ExpressionToken& target = kFunctionOperators[kFunctionOperators[i].trueTarget];
                    if (target.op == 7 || target.op == 8 || target.op == 2 || target.op == 3)
                        done = true;
                    else
                        kFunctionOperators[i].trueTarget = target.trueTarget;
                }
                done = false;
                while (!done)
                {
                    ExpressionToken& target = kFunctionOperators[kFunctionOperators[i].falseTarget];
                    if (target.op == 7 || target.op == 8 || target.op == 2 || target.op == 3)
                        done = true;
                    else
                        kFunctionOperators[i].falseTarget = target.falseTarget;
                }
                ++i;
            }
        }

    }

    bPrethreaded = true;
}
