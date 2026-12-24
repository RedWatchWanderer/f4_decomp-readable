#include "f4_common.h"

inline void* operator new(size_t, void* p) throw() { return p; }

class IBehaviorGraphSwapSingleton
{
public:
    virtual ~IBehaviorGraphSwapSingleton();
};

class IBehaviorGraphSymbolSwapSingleton
{
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();
};

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton
{
public:
    BSBehaviorGraphSwapSingleton() throw() {}
    virtual ~BSBehaviorGraphSwapSingleton();
    static void InitSDM();
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_100;     // pinstanceS
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_204;                              // cBuffer
extern IBehaviorGraphSwapSingleton* IBehaviorGraphSwapSingleton_pInstance;
extern IBehaviorGraphSymbolSwapSingleton* IBehaviorGraphSymbolSwapSingleton_pInstance;
extern void* BSTSingletonSDMBase_pinstanceS_329;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_205;
void* CleanupQueue_ctor_BSBehaviorGraphSwapSingleton(void* queue);

// src: PC_PDB_2019 0x1416f3270
void BSBehaviorGraphSwapSingleton::InitSDM()
{
    BSBehaviorGraphSwapSingleton* instance = BSTSingletonSDMBase_pinstanceS_100;
    if (!instance)
    {
        instance = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_204) BSBehaviorGraphSwapSingleton();
        BSTSingletonSDMBase_pinstanceS_100 = instance;
    }
    IBehaviorGraphSwapSingleton_pInstance = instance;
    IBehaviorGraphSymbolSwapSingleton* sym = instance;
    IBehaviorGraphSymbolSwapSingleton_pInstance = sym;
    if (!BSTSingletonSDMBase_pinstanceS_329)
        BSTSingletonSDMBase_pinstanceS_329 = CleanupQueue_ctor_BSBehaviorGraphSwapSingleton(&BSTSingletonSDMOpStaticBuffer_cBuffer_205);
}
