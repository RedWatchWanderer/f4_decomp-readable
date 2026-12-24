// Functions of bnet/VCCS/Fulfillment/Details in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <cstring>
#include <memory>

// @f4 0x142612120
namespace ns_bnet_VCCS_Fulfillment_Details_dtor {
struct Details;

__int64 __fastcall bnet_VCCS_Fulfillment_Entitlement_dtor(Details* self);
__int64 __fastcall bnet_VCCS_Currency_Info_dtor(Details* self);

struct Details {
    char pad[0x238];
    int state;
};

// bnet::VCCS::Fulfillment::Details::~Details  // src: PDB 1.10.155
void __fastcall bnet_VCCS_Fulfillment_Details_dtor(Details* self) {
    int state = self->state;
    if (state != 0x7FFFFFFF) {
        switch (state) {
            case 0: bnet_VCCS_Fulfillment_Entitlement_dtor(self); break;
            case 1: bnet_VCCS_Currency_Info_dtor(self); break;
        }
    }
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_dtor

// @f4 0x142612240
namespace ns_bnet_VCCS_Fulfillment_Details_operator_assign {
// src: reasoned -- tagged record; state at +0x238 selects destructor and
// copy-constructor variants in this assignment operator.
struct Record {
    char m_pad[0x238];
    int  m_state;
};
extern "C" {
    void bnet_VCCS_Fulfillment_Entitlement_dtor(void* p);
    void bnet_VCCS_Currency_Info_dtor(void* p);
}
struct StringRecord {
    char m_pad[0x230];
    StringRecord(const StringRecord& other);
};
namespace bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement { struct Obj { Obj(const Obj& other); }; }

enum { INVALID_STATE = 0x7fffffff };

Record* bnet_VCCS_Fulfillment_Details_operator_assign(Record* self, const Record* src)
{
    if (self->m_state != INVALID_STATE) {
        switch (self->m_state) {
        case 0: bnet_VCCS_Fulfillment_Entitlement_dtor(self); break;
        case 1: bnet_VCCS_Currency_Info_dtor(self); break;
        }
    }
    int state = src->m_state;
    self->m_state = state;
    if (state != INVALID_STATE) {
        switch (state) {
        case 0: { void* q = self; new (q) bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement::Obj(*(const bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement::Obj*)src); (void)q; } break;
        case 1: { void* q = self; new (q) StringRecord(*(const StringRecord*)src); (void)q; } break;
        }
    }
    return self;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_operator_assign

// @f4 0x1426122e0
namespace ns_bnet_VCCS_Fulfillment_Details_operator_assign_2 {
// src: reasoned -- tagged record; state at +0x238 selects destructor and
// copy-constructor variants in this assignment operator.
struct Record {
    char m_pad[0x238];
    int  m_state;
};
extern "C" {
    void bnet_VCCS_Fulfillment_Entitlement_dtor(void* p);
    void bnet_VCCS_Currency_Info_dtor(void* p);
}
struct StringRecord {
    char m_pad[0x230];
    StringRecord(const StringRecord& other);
};
namespace bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement { struct Obj { Obj(const Obj& other); }; }

enum { INVALID_STATE = 0x7fffffff };

Record* bnet_VCCS_Fulfillment_Details_operator_assign_2(Record* self, const Record* src)
{
    if (self->m_state != INVALID_STATE) {
        switch (self->m_state) {
        case 0: bnet_VCCS_Fulfillment_Entitlement_dtor(self); break;
        case 1: bnet_VCCS_Currency_Info_dtor(self); break;
        }
    }
    int state = src->m_state;
    self->m_state = state;
    if (state != INVALID_STATE) {
        switch (state) {
        case 0: { void* q = self; new (q) bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement::Obj(*(const bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement::Obj*)src); (void)q; } break;
        case 1: { void* q = self; new (q) StringRecord(*(const StringRecord*)src); (void)q; } break;
        }
    }
    return self;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_operator_assign_2
