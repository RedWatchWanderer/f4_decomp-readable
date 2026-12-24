// Functions of bnet/UniquePtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>

// @f4 0x142611230
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_dtor

// @f4 0x142611270
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_dtor {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_dtor();
};

void OwnedResource::bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_dtor()
{
    if (release)
    {
        release(resource);
    }
    resource = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_dtor

// @f4 0x1426117c0
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_BalanceRequest_reset

// @f4 0x142611800
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseRequest_reset
