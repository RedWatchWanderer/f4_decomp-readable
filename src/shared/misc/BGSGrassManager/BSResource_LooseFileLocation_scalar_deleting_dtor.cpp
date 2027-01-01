// src: PC_PDB_2019 0x140195f40
#include "f4_common.h"
#include "MemoryManager.h"

extern "C" {
extern void (*lambda_b53adc36_operator_call_data)(void*);
}

class BSFixedString {
public:
    ~BSFixedString();
    void* m_pData;
};

void f4_free(void* p);

void f4_free(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

inline void operator delete(void* p)
{
    f4_free(p);
}

namespace BSResource {

class Location {
public:
    virtual ~Location()
    {
        if (m_bOwned)
            lambda_b53adc36_operator_call_data(this);
    }
protected:
    bool m_bOwned;
};

class LooseFileLocation : public Location {
public:
    virtual ~LooseFileLocation();

    BSFixedString Prefix;
    unsigned int uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

LooseFileLocation::~LooseFileLocation()
{
}

}
