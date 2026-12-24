// Functions of bnet/VCCS/Fulfillment/Details in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>

// @f4 0x142611d20
namespace ns_bnet_VCCS_Fulfillment_Details_ctor {
// Copies a tagged record: copies the tag at +0x238, then constructs the payload in place
// depending on the tag (0 = default payload, 1 = string-record copy, max = nothing). Returns this.
// src: names from shared map: StringRecord copy ctor; reasoned: Record, Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement, bnet_VCCS_Fulfillment_Details_ctor
struct StringRecord {
    __int64 data[71];
    StringRecord(const StringRecord& o);
    ~StringRecord();
};
struct Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement {
    Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement();
    ~Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement();
};
struct Record {
    __int64 data[71];
    int tag;
    void make_empty() { Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement* p = (Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement*)this; ::new ((void*)p) Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement(); }
    void make_string(const Record& o) { StringRecord* p = (StringRecord*)this; ::new ((void*)p) StringRecord(*(const StringRecord*)&o); }
};

Record* bnet_VCCS_Fulfillment_Details_ctor(Record* self, const Record& o)
{
    self->tag = o.tag;
    if (self->tag != 0x7fffffff) {
        switch (self->tag) {
        case 0:
            self->make_empty();
            break;
        case 1:
            self->make_string(o);
            break;
        }
    }
    return self;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_ctor

// @f4 0x142611d80
namespace ns_bnet_VCCS_Fulfillment_Details_ctor_2 {
// Copies a tagged record: copies the tag at +0x238, then constructs the payload in place
// depending on the tag (0 = default payload, 1 = string-record copy, max = nothing). Returns this.
// src: names from shared map: StringRecord copy ctor; reasoned: Record, Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement, bnet_VCCS_Fulfillment_Details_ctor_2
struct StringRecord {
    __int64 data[71];
    StringRecord(const StringRecord& o);
    ~StringRecord();
};
struct Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement {
    Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement();
    ~Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement();
};
struct Record {
    __int64 data[71];
    int tag;
    void make_empty() { Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement* p = (Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement*)this; ::new ((void*)p) Empty_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement(); }
    void make_string(const Record& o) { StringRecord* p = (StringRecord*)this; ::new ((void*)p) StringRecord(*(const StringRecord*)&o); }
};

Record* bnet_VCCS_Fulfillment_Details_ctor_2(Record* self, const Record& o)
{
    self->tag = o.tag;
    if (self->tag != 0x7fffffff) {
        switch (self->tag) {
        case 0:
            self->make_empty();
            break;
        case 1:
            self->make_string(o);
            break;
        }
    }
    return self;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_ctor_2
