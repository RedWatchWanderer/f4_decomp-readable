// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,71>: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_RefCountImpl.h"

namespace Scaleform { struct MemAddressStub; class MemoryHeap; class RefCountImpl; }

namespace Scaleform {
// An instance as the record shows it; the template itself has no header yet.
template<class T0, int V1> class RefCountBaseStatImpl;
template<>
class RefCountBaseStatImpl<Scaleform::RefCountImpl,71> : public Scaleform::RefCountImpl
{
public:
    // virtual functions of this class in vftable order
    virtual ~RefCountBaseStatImpl();
    RefCountBaseStatImpl();
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void *);
};   // size 0x10
}

typedef Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,71> inst_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_71;
static_assert(sizeof(inst_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_71) == 0x10, "sizeof(inst_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_71)");
