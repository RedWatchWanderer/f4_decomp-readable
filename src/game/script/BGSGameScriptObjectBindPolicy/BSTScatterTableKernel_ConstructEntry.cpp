#include "f4_common.h"
#include <new>

class BSFixedString_ctor_BSFixedString_
{
public:
    BSFixedString_ctor_BSFixedString_(const BSFixedString_ctor_BSFixedString_& other) throw();
    const char* pData;
};

struct ScatterEntry_141324f00;

namespace BSScript {

class Variable
{
public:
    Variable() throw()
    {
        type.first = 0;
        type.low = 0;
        uiValue = 0;
    }
    friend struct ::ScatterEntry_141324f00;
private:
    void Assign(const Variable& other) throw();
public:

    union
    {
        uint64_t first;
        uint32_t low;
    } type;                 // 0x00
    uint64_t uiValue;       // 0x08
};

}

struct ScatterEntry_141324f00
{
    BSFixedString_ctor_BSFixedString_ key;    // 0x00
    BSScript::Variable value;           // 0x08
    ScatterEntry_141324f00* pNext;      // 0x18

    ScatterEntry_141324f00(const BSFixedString_ctor_BSFixedString_& k, const BSScript::Variable& v, ScatterEntry_141324f00* next) throw()
        : key(k)
    {
        value.Assign(v);
        pNext = next;
    }
};

void BSTScatterTableKernel_ConstructEntry_BGSGameScriptObjectBindPolicy(ScatterEntry_141324f00* entry, ScatterEntry_141324f00* next, const BSFixedString_ctor_BSFixedString_& key, const BSScript::Variable& value)
{
    new (entry) ScatterEntry_141324f00(key, value, next);
}
