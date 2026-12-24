// Functions of Havok/behavior/behavior/statemachine/hkbStateListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418bc6f0
namespace ns_hkbStateListener_clone {
// src: PC_PDB_2019 (hkbStateListener), 16 bytes
class hkbStateListener {
public:
    virtual hkbStateListener* clone();
};

// The base listener cannot be copied.
// src: PC_PDB_2019 0x1418bc6f0
hkbStateListener* hkbStateListener::clone()
{
    return NULL;
}
}   // namespace ns_hkbStateListener_clone
