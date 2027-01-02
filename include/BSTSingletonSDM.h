// BSTSingletonSDM.h: BSTSingletonSDM<T, Op> (bscore, struct, 1 byte, no fields): the empty base of the engine's
// static-buffer singletons, e.g. UISaveLoadManager. Header wave, 10 Dec 2026: from the PC_PDB_2019 facts (credit: mathisto).
// Its base chain is the PDB's: BSTSingletonSDMBase<BSTSDMTraits<T, Op<T>>>, whose two empty bases sit at offsets 0 and 1.
// That second empty base is why VS2012 gives the base a byte of its own in a derived class (UISaveLoadManager: vfptr 0,
// base 8, first field 0x10), as the PDB records; a plain empty base would be folded away.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt).
#pragma once
#include "f4_common.h"

template<class T0> struct BSTSingletonSDMOpStaticBuffer
{
    static void Destroy(T0* apObject) { apObject->~T0(); }      // the object stands in a static buffer: only its destructor runs
#if defined(BSTSINGLETONSDM_SPECIAL_MEMBERS)
    // opt-in, needs <new> and the class of the object
    static void* QBuffer()
    {
        __declspec(align(16)) static char cBuffer[sizeof(T0)];
        return cBuffer;
    }
    static T0* Create() { return new (QBuffer()) T0; }
#endif
};

template<class T0, class T1> struct BSTSDMTraits
{
};

template<class T0> struct BSTSingletonSDMBase;

template<class T0, class T1> struct BSTSingletonSDMBase<BSTSDMTraits<T0, T1> > : public BSTSDMTraits<T0, T1>, public T1
{
    static void KillSDM()
    {
        T0*& pInstance = QInstancePtr();
        if (pInstance)
        {
            T1::Destroy(pInstance);
            pInstance = 0;
        }
    }

    static T0& QInstance() { return *QInstancePtr(); }   // src: PC_PDB_2019, like QInstancePtr
#if defined(BSTSINGLETONSDM_SPECIAL_MEMBERS)
    // makes the one object unless it is there
    static void InitSDM()
    {
        if (!QInstancePtr())
            QInstancePtr() = T1::Create();
    }
#endif

private:
    static T0*& QInstancePtr()
    {
        static T0* pinstanceS;      // the one object, or null
        return pinstanceS;
    }
};

template<class T0, template<class> class T1> struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >
{
    static T0& QInstance() { return BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >::QInstance(); }   // src: PC_PDB_2019
};
