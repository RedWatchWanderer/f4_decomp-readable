#include "f4_common.h"
#include <new>

class BSFixedString_ctor_2_
{
public:
    BSFixedString_ctor_2_(const BSFixedString_ctor_2_& other) throw();
    const char* pData;
};

struct ScatterEntry;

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
    friend struct ::ScatterEntry;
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

struct ScatterEntry
{
    BSFixedString_ctor_2_ key;    // 0x00
    BSScript::Variable value;           // 0x08
    ScatterEntry* pNext;      // 0x18

    ScatterEntry(const BSFixedString_ctor_2_& k, const BSScript::Variable& v, ScatterEntry* next) throw()
        : key(k)
    {
        value.Assign(v);
        pNext = next;
    }
};

void BSTScatterTableKernel_ConstructEntry_Variable(ScatterEntry* entry, ScatterEntry* next, const BSFixedString_ctor_2_& key, const BSScript::Variable& value)
{
    new (entry) ScatterEntry(key, value, next);
}
