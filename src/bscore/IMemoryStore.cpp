// Functions of bscore/IMemoryStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b1df80
namespace ns_IMemoryStoreBase_ctor {
struct DispatchObject { const void* dispatch; };
extern const char IMemoryStoreBase_vftable[];

DispatchObject* IMemoryStoreBase_ctor(DispatchObject* self)
{
    self->dispatch = IMemoryStoreBase_vftable;
    return self;
}
}   // namespace ns_IMemoryStoreBase_ctor

// @f4 0x141b1dfa0
namespace ns_IMemoryStoreBase_dtor {
// The destructor of IMemoryStoreBase: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase();
};

IMemoryStoreBase::~IMemoryStoreBase()
{
}
}   // namespace ns_IMemoryStoreBase_dtor

// @f4 0x141b1dfc0
namespace ns_IMemoryStore_ctor {
struct DispatchObject { const void* dispatch; };
extern const char IMemoryStore_vftable[];

DispatchObject* IMemoryStore_ctor(DispatchObject* self)
{
    self->dispatch = IMemoryStore_vftable;
    return self;
}
}   // namespace ns_IMemoryStore_ctor

// @f4 0x141b1dfe0
namespace ns_IMemoryStore_dtor {
// src: RTTI
class IMemoryStoreBase
{
public:
    IMemoryStoreBase() {}
    virtual ~IMemoryStoreBase();

    void IMemoryStore_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IMemoryStoreBase::IMemoryStore_dtor()
{
    this->IMemoryStoreBase::IMemoryStoreBase();
}
}   // namespace ns_IMemoryStore_dtor
