// Functions of Umbra/QueryExt in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1428ae240
namespace ns_Umbra_QueryExt_getMemoryRequirement {
namespace Umbra
{
class StackAlloc;
class ImpTome;
class Tome;
void Umbra_StackAlloc_ctor_void_u_int64(StackAlloc* allocator, void* buffer, int size);
void Umbra_StackAlloc_dtor(StackAlloc* allocator);
ImpTome* Umbra_QueryState_importRemoteObj(StackAlloc* allocator, const Tome* tome, int size);
int Umbra_Tome_getStatus(const ImpTome* tome);
size_t Umbra_PathFinder_getMemoryRequirement(const ImpTome* tome);

class StackAlloc
{
 public:
    StackAlloc(void* buffer, int size)
    {
        Umbra_StackAlloc_ctor_void_u_int64(this, buffer, size);
    }

    ~StackAlloc()
    {
        Umbra_StackAlloc_dtor(this);
    }

 private:
    unsigned char m_state[0x28];
};

class QueryExt
{
 public:
    enum QueryType
    {
        QUERYTYPE_PATH = 0
    };

    static size_t getMemoryRequirement(QueryType type, const Tome* tome);
};

// src: PDB 1.10.155 0x1428ae240 (Umbra::QueryExt::getMemoryRequirement); shape from the CK twin 0x142bd5da0
size_t QueryExt::getMemoryRequirement(QueryType type, const Tome* tome)
{
    if (type != QUERYTYPE_PATH)
        return 0;
    if (!tome)
        return 0;
    unsigned char buffer[0x170];
    StackAlloc allocator(buffer, sizeof(buffer));
    ImpTome* imp = Umbra_QueryState_importRemoteObj(&allocator, tome, 0x150);
    size_t result;
    if (Umbra_Tome_getStatus(imp))
        result = 0;
    else
        result = Umbra_PathFinder_getMemoryRequirement(imp);
    return result;
}
}
}   // namespace ns_Umbra_QueryExt_getMemoryRequirement
