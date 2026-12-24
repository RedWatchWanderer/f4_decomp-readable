// Functions of bnet/Network/ThreadContainer/ThreadOptions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <xutility>
#include <intrin.h>
#include <winsock2.h>
#include <memory>
#include <string.h>

// @f4 0x1425edbc0
namespace ns_bnet_Network_ThreadContainer_ThreadOptions_ctor_FixedVector {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  T *allocate(size_t);
  void deallocate(T *, size_t);
};
template <class T, int N, int Dynamic, class A = StdAllocator<T>>
class FixedVector;

template <class T, int N, class A> class FixedVector<T, N, 0, A> {
  size_t m_size;
  T m_buffer[N];

public:
  const T *begin() const { return m_buffer; }
  const T *end() const { return m_buffer + m_size; }
  size_t size() const { return m_size; }
};
extern void std_vector_Reallocate_bnet(void *, size_t);
extern void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(void *, const int &);
extern void std_vector_push_back_uint64_bnet_2(void *, const unsigned __int64 &);
extern void bnet_impl_FixedVector_CopyStaticToDynamic_4_1(void *, size_t);
extern void bnet_impl_FixedVector_CopyStaticToDynamic_int_4(void *, size_t);
template <class T, int N, class A> class FixedVector<T, N, 1, A> {
  std::vector<T, A> m_dynamicBuffer;
  size_t m_size;
  T m_buffer[N];

public:
  FixedVector() : m_size(0) {}
  ~FixedVector();
  void reserve(size_t count);
  void push_back(const T &value);
};

template <>
inline void FixedVector<unsigned __int64, 4, 1>::reserve(size_t count) {
  size_t capacity = !m_dynamicBuffer.empty() ? m_dynamicBuffer.capacity() : 4;
  if (count > capacity && m_dynamicBuffer.capacity() < count) {
    if (count > m_dynamicBuffer.max_size())
      std::_Xlength_error("vector<T> too long");
    std_vector_Reallocate_bnet(&m_dynamicBuffer, count);
  }
}
template <> inline void FixedVector<int, 4, 1>::reserve(size_t count) {
  if (count > (!m_dynamicBuffer.empty() ? m_dynamicBuffer.capacity() : 4))
    m_dynamicBuffer.reserve(count);
}
template <>
inline void
FixedVector<unsigned __int64, 4, 1>::push_back(const unsigned __int64 &value) {
  if (!m_dynamicBuffer.empty()) {
    std_vector_push_back_uint64_bnet_2(&m_dynamicBuffer, value);
    m_size = m_dynamicBuffer.size();
  } else {
    size_t size = m_size + 1;
    if (size > 4) {
      bnet_impl_FixedVector_CopyStaticToDynamic_4_1(this, size);
      std_vector_push_back_uint64_bnet_2(&m_dynamicBuffer, value);
      m_size = m_dynamicBuffer.size();
    } else {
      new (m_buffer + (size - 1)) unsigned __int64(value);
      ++m_size;
    }
  }
}
template <> inline void FixedVector<int, 4, 1>::push_back(const int &value) {
  if (!m_dynamicBuffer.empty()) {
    m_dynamicBuffer.push_back(value);
    m_size = m_dynamicBuffer.size();
  } else {
    size_t size = m_size + 1;
    if (size > 4) {
      bnet_impl_FixedVector_CopyStaticToDynamic_int_4(this, size);
      std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(&m_dynamicBuffer, value);
      m_size = m_dynamicBuffer.size();
    } else {
      new (m_buffer + (size - 1)) int(value);
      ++m_size;
    }
  }
}
} // namespace _impl
namespace Network {
class ThreadContainer {
public:
  class ThreadOptions {
    _impl::FixedVector<unsigned __int64, 4, 1> affinity;
    _impl::FixedVector<int, 4, 1> priorities;

  public:
    template <class Affinity, class Priority>
    ThreadOptions(const Affinity &, const Priority &);
  };
};
typedef _impl::FixedVector<unsigned __int64, 32, 0> Affinity;
typedef _impl::FixedVector<int, 32, 0> Priority;
// src: PDB 1.10.155
template <>
ThreadContainer::ThreadOptions::ThreadOptions(const Affinity &cpus,
                                              const Priority &levels) {
  affinity.reserve(cpus.size());
  for (const unsigned __int64 *i = cpus.begin(), *last = cpus.end(); i != last;
       ++i)
    affinity.push_back(*i);
  priorities.reserve(levels.size());
  for (const int *i = levels.begin(), *last = levels.end(); i != last; ++i)
    priorities.push_back(*i);
}
} // namespace Network
} // namespace bnet
}   // namespace ns_bnet_Network_ThreadContainer_ThreadOptions_ctor_FixedVector

// @f4 0x1425f25c0
namespace ns_bnet_Network_ThreadContainer_ThreadOptions_dtor {
// bnet_Network_ThreadContainer_ThreadOptions_dtor is the compiler's destructor for the small-value pair that bnet_Network_ThreadContainer_ctor builds on
// its stack (bnet_Network_ThreadContainer_ThreadOptions_ctor constructs it, this frees it).  src: reasoned name (caller/copy constructors)
//
// Each member is a small vector: begin/end/capacityEnd pointers for a heap block, a 64-bit element
// count, and an inline buffer that is used while begin == end.  The destructor drops the heap block
// through the engine's global block free.  src: reasoned name (the copy routines' inline/heap test)
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Vec8 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint64_t items[4];

    ~Vec8() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper_address(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct Vec4 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint32_t items[8];

    ~Vec4() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper_address(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct SmallVecPair {
    Vec8 a;
    Vec4 b;
    ~SmallVecPair();
};

SmallVecPair::~SmallVecPair()
{
}
}   // namespace ns_bnet_Network_ThreadContainer_ThreadOptions_dtor
