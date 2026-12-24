// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141a8b890
namespace ns_hknpCharacterProxyInternals_findContact {
struct Candidate {
    uint8_t unk00[0x40];
};

struct CandidateList {
    Candidate* data;
    int32_t count;
};

struct Context {
    uint8_t unk00[0x28];
    int32_t limit;
};

float hknpCharacterProxyInternals_compareContacts(void* a, Context* context, Candidate* candidate);

int32_t hknpCharacterProxyInternals_findContact(void* a, Context* context, CandidateList* list, float threshold)
{
    int32_t best = -1;
    if (context->limit != 0x7fffffff)
    {
        float bestValue = threshold;
        int32_t i = 0;
        while (i < list->count)
        {
            Candidate* candidate = &list->data[i];
            float value = hknpCharacterProxyInternals_compareContacts(a, context, candidate);
            if (value < bestValue)
            {
                bestValue = value;
                best = i;
            }
            ++i;
        }
    }
    return best;
}
}   // namespace ns_hknpCharacterProxyInternals_findContact
