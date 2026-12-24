// Functions of Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141700da0
namespace ns_hkbRagdollDriver_discardRagdollPoseWS {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void hkMemoryRouter_easyFree(void* self, void* ptr);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkbRagdollDriver_discardRagdollPoseWS_Struct {
    uint64_t unk00[15];
    void* unk78;
};

extern "C" void hkbRagdollDriver_discardRagdollPoseWS(hkbRagdollDriver_discardRagdollPoseWS_Struct* self)
{
    void* ptr = self->unk78;
    if (ptr != nullptr) {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter_easyFree(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58), ptr);
        self->unk78 = nullptr;
    }
}
}   // namespace ns_hkbRagdollDriver_discardRagdollPoseWS

// @f4 0x141700df0
namespace ns_hkbRagdollDriver_addRagdollToWorld {
extern "C" void hkbContext_markPhysicsForWrite(void* self);
extern "C" void* hkbContext_getPhysicsInterface(void* self);
extern "C" void hkbContext_unmarkPhysicsForWrite(void* self);

struct Cls {
    uint8_t unk00[0x1c];
    uint8_t unk1c;
    uint8_t unk1d[0x53];
    void* unk70;
    uint8_t unk78[0x3c];
    uint8_t unk_b4;
};

extern "C" void hkbRagdollDriver_addRagdollToWorld(Cls* self, void* arg)
{
    if (self->unk_b4 != 0) {
        if (self->unk1c != 0) {
            void** vtbl = *reinterpret_cast<void***>(self->unk70);
            if (!reinterpret_cast<bool(*)(void*)>(vtbl[4])(self->unk70)) {
                hkbContext_markPhysicsForWrite(arg);
                void* r = hkbContext_getPhysicsInterface(arg);
                void** vtbl2 = *reinterpret_cast<void***>(self->unk70);
                void* out;
                reinterpret_cast<void(*)(void*, void**, void*)>(vtbl2[0x14])(self->unk70, &out, r);
                hkbContext_unmarkPhysicsForWrite(arg);
            }
        }
        self->unk_b4 = 0;
    }
}
}   // namespace ns_hkbRagdollDriver_addRagdollToWorld
