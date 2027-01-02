#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include <memory>
#include <new>
#include <string>
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x1414868b0
// std::_Wrap_alloc<std::allocator<Json::PathArgument> >::construct<Json::PathArgument,Json::PathArgument&>

namespace Json
{

class PathArgument
{
public:
    enum Kind
    {
        nullValue,
        arrayIndex,
        key
    };

    std::string key_;
    unsigned int index_;
    Kind kind_;
};

} // namespace Json

template void std::_Wrap_alloc<std::allocator<Json::PathArgument> >::construct<Json::PathArgument, Json::PathArgument&>(Json::PathArgument* _Ptr, Json::PathArgument& _V0);
