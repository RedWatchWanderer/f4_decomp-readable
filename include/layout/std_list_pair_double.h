// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct std_List_node_pair_double;

struct std_list_pair_double
{
    std_List_node_pair_double* _Myhead;   // 0x00
    unsigned __int64 _Mysize;   // 0x08
};   // 0x10
}
