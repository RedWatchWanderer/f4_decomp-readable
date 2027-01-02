#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include <string>
#include <new>
#include <xmemory>
#include "GameOperatorNew.h"

namespace Json
{
enum Kind
{
    kind_unknown = 0
};

class PathArgument
{
public:
    std::string key_;
    unsigned int index_;
    Kind kind_;
};
}

// src: PC_PDB_2019 0x141486a00
template void std::_Wrap_alloc<std::allocator<Json::PathArgument> >::construct<Json::PathArgument, Json::PathArgument const&>(Json::PathArgument*, Json::PathArgument const&);

void std_Wrap_alloc_allocator_PathArgument_construct_PathArgument(std::_Wrap_alloc<std::allocator<Json::PathArgument> >* a, Json::PathArgument* _Ptr, Json::PathArgument const& _V0)
{
    a->construct(_Ptr, _V0);
}
