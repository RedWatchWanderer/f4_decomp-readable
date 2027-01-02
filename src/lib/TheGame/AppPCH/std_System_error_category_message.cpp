#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include <string>
#include "GameOperatorNew.h"

namespace std { __declspec(dllimport) const char* __cdecl _Winerror_map(int); }

struct SystemErrorCategory
{
    virtual std::string message(int _Errcode) const;
};

std::string SystemErrorCategory::message(int _Errcode) const
{
    const char* _Name = std::_Winerror_map(_Errcode);
    return std::string(_Name != 0 ? _Name : "unknown error");
}
