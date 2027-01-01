#include "f4_common.h"
#include <new>

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    const char* pData;
};

struct ScatterEntry;

namespace BSScript {

class Variable
{
public:
    Variable() throw()
    {
        VarType.first = 0;
        VarType.low = 0;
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
    } VarType;                 // 0x00
    uint64_t uiValue;       // 0x08
};

}

struct ScatterEntry
{
    BSFixedString Key;    // 0x00
    BSScript::Variable Value;           // 0x08
    ScatterEntry* pNext;      // 0x18

    ScatterEntry(const BSFixedString& k, const BSScript::Variable& v, ScatterEntry* next) throw()
        : Key(k)
    {
        Value.Assign(v);
        pNext = next;
    }
};

void BSTScatterTableKernel_ConstructEntry_Variable(ScatterEntry* apEntry, ScatterEntry* apNext, const BSFixedString& aKey, const BSScript::Variable& aValue)
{
    new (apEntry) ScatterEntry(aKey, aValue, apNext);
}
