// Functions of bnet/UniquePtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142649eb0
namespace ns_bnet_UniquePtr_StaticCast_38 {
namespace bnet {

class BaseTarget {};
class DerivedSource : public BaseTarget {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget> bnet_UniquePtr_StaticCast_38(
    bnet::UniquePtr<bnet::DerivedSource>&& ptr,
    void (*newDeleter)(bnet::BaseTarget*))
{
    bnet::UniquePtr<bnet::DerivedSource> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget>(static_cast<bnet::BaseTarget*>(tmp.Release()), newDeleter);
}
}   // namespace ns_bnet_UniquePtr_StaticCast_38
