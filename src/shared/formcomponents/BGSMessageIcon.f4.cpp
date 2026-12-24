// Functions of shared/formcomponents/BGSMessageIcon in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1401426b0
namespace ns_BGSMessageIcon_SetMessageIconTextureName {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSFixedString {
public:
    // BSFixedString::operator<<(char*)  // src: modding community (Buffout 4 PDB)
    void BSFixedString_operator_shl(char* value);
};

// src: RTTI (class key)
class BGSMessageIcon {
public:
    void SetMessageIconTextureName(char* value);

    uint8_t pad00[0x10];
    BSFixedString bSFixedString;
};

// Forwards to the bSFixedString in memory context 98.  src: modding community (Buffout 4 PDB)
void BGSMessageIcon::SetMessageIconTextureName(char* value)
{
    MemoryContextScope context(98);
    bSFixedString.BSFixedString_operator_shl(value);
}
}   // namespace ns_BGSMessageIcon_SetMessageIconTextureName
