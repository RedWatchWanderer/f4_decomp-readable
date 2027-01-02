#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include <string>
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x140262e00
namespace std { __declspec(dllimport) const char* _Syserror_map(int code); }

class _Iostream_error_category {
public:
    std::basic_string<char> message(int _Errcode) const;
};

std::basic_string<char> _Iostream_error_category::message(int _Errcode) const
{
    if (_Errcode == 1)
        return std::basic_string<char>("iostream stream error");
    const char* msg = std::_Syserror_map(_Errcode);
    if (!msg) msg = "unknown error";
    return std::basic_string<char>(msg);
}
