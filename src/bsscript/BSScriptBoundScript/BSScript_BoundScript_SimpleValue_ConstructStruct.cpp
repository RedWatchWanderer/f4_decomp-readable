#include "f4_common.h"
#include "MemoryManager.h"

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript
{
class BoundScript
{
public:
    enum DiffType { kUnchanged = 1 };  // enumerator name guessed; 1 is the constructed value

    class SimpleValue
    {
    public:
        SimpleValue()
        {
            eType = 0;
            eDiffType = kUnchanged;
            data[1] = 0;
            data[0] = 0;
        }
        ~SimpleValue();

    private:
        void ConstructStruct(unsigned int auiSize);
        unsigned int eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];  // Value storage, including struct size and member pointer.
    };
};
}

// Struct member name inferred from its key and value.
struct StructMember
{
    BSFixedString name;
    BSScript::BoundScript::SimpleValue value;
};

// src: PC_PDB_2019 0x1426fe470
void BSScript::BoundScript::SimpleValue::ConstructStruct(unsigned int auiSize)
{
    data[0] = auiSize;
    if (auiSize)
        data[1] = reinterpret_cast<__int64>(new StructMember[auiSize]);
    else
        data[1] = 0;
}
