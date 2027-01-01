#include "f4_common.h"
#include <sstream>

class Json {
public:
    class Value {
    public:
        const Value& operator[](int index) const;
        const Value& operator[](unsigned int index) const;
    };
};


extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* expression, const wchar_t* file, unsigned int line);
extern "C" __declspec(dllimport) void __cdecl abort();

const Json::Value& Json::Value::operator[](int index) const
{
    if (index < 0) {
        std::ostringstream oss;
        oss << "in Json::Value::operator[](int index) const: index cannot be negative";
        _wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 0xd11);
        abort();
    }
    return (*this)[(unsigned int)index];
}
