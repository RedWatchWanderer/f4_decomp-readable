#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include <memory>
#include <new>
#include <string>
#include "GameOperatorNew.h"

namespace Json
{
class PathArgument
{
public:
    enum Kind
    {
        kindNone,
        kindIndex
    };

    std::string key_;
    unsigned int index_;
    Kind kind_;
};
}

// src: PC_PDB_2019 0x141486bc0
template<> template<>
void std::allocator_traits<std::allocator<Json::PathArgument>>::construct<Json::PathArgument, Json::PathArgument>(
    std::allocator<Json::PathArgument>& _Al,
    Json::PathArgument* _Ptr,
    Json::PathArgument&& _V0)
{
    ::new (_Ptr) Json::PathArgument(_V0);
}
