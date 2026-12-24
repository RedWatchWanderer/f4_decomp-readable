// Functions of bnet/Network/ThreadContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>

// @f4 0x1425f2590
namespace ns_bnet_Network_ThreadContainer_dtor {
extern void bnet_Network_ThreadContainer_Join(void*);

struct Holder {
    ~Holder();
};

struct bnet_Network_ThreadContainer_dtor : Holder {
    ~bnet_Network_ThreadContainer_dtor();
};

bnet_Network_ThreadContainer_dtor::~bnet_Network_ThreadContainer_dtor()
{
    bnet_Network_ThreadContainer_Join(this);
}
}   // namespace ns_bnet_Network_ThreadContainer_dtor
