// Functions of Havok/behavior/behavior/generator/hkbGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418a5050
namespace ns_hkbGeneratorSyncInfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsSlot
{
    void* unk00[0xb];
    void* unk58;
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* pointer, uint32_t size);
};

void hkbGeneratorSyncInfo_operator_delete(void* pointer)
{
    if (pointer == 0)
        return;

    TlsSlot* tls = (TlsSlot*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object* allocator = (Object*)tls->unk58;
    allocator->unk10(pointer, 0xa8);
}
}   // namespace ns_hkbGeneratorSyncInfo_operator_delete
