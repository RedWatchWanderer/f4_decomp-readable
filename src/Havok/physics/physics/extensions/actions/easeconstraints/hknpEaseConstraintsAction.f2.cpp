// Functions of Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141884740
namespace ns_hknpEaseConstraintsAction_restoreConstraints {
class hkContext;

// Havok array header: data, size, capacity and flags.
struct hkArrayHeader {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hknpEaseConstraintsAction_restoreLimits(hkContext* context, hkArrayHeader* first, hkArrayHeader* second);

struct hkTimedArrays {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float time;       // +0x28
    uint32_t unk2C;
    hkArrayHeader first;   // +0x30
    hkArrayHeader second;  // +0x40

    void hknpEaseConstraintsAction_restoreConstraints(hkContext* context, float newTime);
};

// Sets the time and clears the counter; at time zero both arrays are handed to the context.
void hkTimedArrays::hknpEaseConstraintsAction_restoreConstraints(hkContext* context, float newTime) {
    time = newTime;
    unk2C = 0;
    if (newTime == 0.0f)
        hknpEaseConstraintsAction_restoreLimits(context, &first, &second);
}
}   // namespace ns_hknpEaseConstraintsAction_restoreConstraints
