#include "f4_common.h"

extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext_1409fd0c0
{
    explicit ScopedMemoryContext_1409fd0c0(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext_1409fd0c0() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class PipboyCompanionService;

inline void* operator new(size_t, void* p) throw() { return p; }

template <class T>
class BSCompanionService
{
public:
    void Initialize() throw();
};

class PipboyCompanionService : public BSCompanionService<PipboyCompanionService>
{
public:
    PipboyCompanionService() throw();
    static void InitSDM();
    char pad[0x1f8];
};

extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_122;   // pinstanceS
extern char BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer;                      // cBuffer

// src: PC_PDB_2019 0x1409fd0c0
void PipboyCompanionService::InitSDM()
{
    ScopedMemoryContext_1409fd0c0 scope(0);
    PipboyCompanionService* instance = BSTSingletonSDMBase_pinstanceS_122;
    if (!instance)
    {
        instance = new (&BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer) PipboyCompanionService();
        BSTSingletonSDMBase_pinstanceS_122 = instance;
    }
    instance->Initialize();
}
