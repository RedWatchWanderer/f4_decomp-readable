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

extern const char string_1353[];
extern const char string_1345[];
extern const char string_1350[];

extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* expression, const wchar_t* file, unsigned int line);
extern "C" __declspec(dllimport) void __cdecl abort();

const Json::Value& Json::Value::operator[](int index) const
{
    if (index < 0) {
        std::ostringstream oss;
        oss << string_1353;
        _wassert((const wchar_t*)string_1350, (const wchar_t*)string_1345, 0xd11);
        abort();
    }
    return (*this)[(unsigned int)index];
}
