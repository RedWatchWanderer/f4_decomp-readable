// Functions of bnet/detail/Optional in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14262c930
namespace ns_bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_dtor {
struct TargetObject {
    uint8_t unk00[0x128];
    uint8_t flag_128;
};

extern "C" {
    void bnet_Ugc_CreationClubAuthorData_dtor(TargetObject* self);
}

void bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_dtor(TargetObject* self) {
    if (self->flag_128 != 0) {
        bnet_Ugc_CreationClubAuthorData_dtor(self);
        self->flag_128 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_dtor
