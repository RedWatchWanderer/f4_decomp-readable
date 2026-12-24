// Functions of bspathfinding/BSNavmeshInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14250ee60
namespace ns_BSNavmeshInfo_SetBounds {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSNavmeshBounds
{
public:
    uint64_t data[6];
};

class BSCompressedNavmeshBounds
{
public:
    BSCompressedNavmeshBounds();
    ~BSCompressedNavmeshBounds();
    void FromBSNavmeshBounds(const BSNavmeshBounds& bounds);

    uint64_t data[6];
};

class BSNavmeshInfo
{
public:
    void SetBounds(BSNavmeshBounds* bounds);

private:
    uint64_t field00, field08, field10, field18, field20, field28, field30, field38, field40;
    BSCompressedNavmeshBounds* compressedBounds; // +0x48
    uint64_t field50;
    uint16_t field58;
    uint8_t flags; // +0x5a
};

// src: PC_PDB_2019 0x14250ee60
void BSNavmeshInfo::SetBounds(BSNavmeshBounds* bounds)
{
    BSCompressedNavmeshBounds* oldBounds = compressedBounds;
    BSNavmeshBounds* newBounds = bounds;
    if (oldBounds)
    {
        oldBounds->~BSCompressedNavmeshBounds();
        MemoryManager::GetSingleton().Deallocate(oldBounds, false);
    }
    if (newBounds)
    {
        void* mem = MemoryManager::GetSingleton().Allocate(0x30, 0, false);
        BSCompressedNavmeshBounds* p = new (mem) BSCompressedNavmeshBounds;
        compressedBounds = p;
        p->FromBSNavmeshBounds(*newBounds);
        flags |= 0x20;
    }
    else
    {
        compressedBounds = 0;
        flags &= ~0x20;
    }
}
}   // namespace ns_BSNavmeshInfo_SetBounds
