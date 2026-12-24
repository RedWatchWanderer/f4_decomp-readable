// Functions of bsplatform/BSModsManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>

// @f4 0x14259b000
namespace ns_bnet_UniquePtr_bnet_UgcPagedContentListResult_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_UgcPagedContentListResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcPagedContentListResult_reset

// @f4 0x14259b040
namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_reset {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

extern "C" void std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_reset(Cls* self, void* value)
{
    void* old = self->ptr;
    if (value != old) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
        self->ptr = value;
    }
}
}   // namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_reset

// @f4 0x14259b0a0
namespace ns_std_unique_ptr_BSStorage_std_default_delete_BSStorage_reset {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_BSStorage_std_default_delete_BSStorage_reset(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace ns_std_unique_ptr_BSStorage_std_default_delete_BSStorage_reset

// @f4 0x14259b0e0
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_resize {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > ByteVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<char> > ByteAlloc;

struct ByteIter
{
    char* m_ptr;
};

struct ByteVector;
ByteIter* std_vector_char_bnet_impl_StdAllocator_char_erase(ByteVector* a_vector, ByteIter* a_result, ByteIter a_first, ByteIter a_last);

void std_Uninit_def_fill_n_BSModsManager(char* first, size_t count, ByteAlloc& al, char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitDefFillN(char* first, size_t count, ByteAlloc& al, char* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_BSModsManager(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct ByteVector : ByteVec
{
    void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(size_t count);
    void std_vector_char_bnet_impl_StdAllocator_char_resize(size_t _Newsize);
};

void ByteVector::std_vector_char_bnet_impl_StdAllocator_char_resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        ByteIter result;
        ByteIter first = { this->_Myfirst + _Newsize };
        ByteIter last = { this->_Mylast };
        std_vector_char_bnet_impl_StdAllocator_char_erase(this, &result, first, last);
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(capacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            _Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_resize

// @f4 0x14259b3a0
namespace ns_compress2 {
// zlib 1.2.7 (the version string "1.2.7" is passed to deflateInit_ here), compress.c.

typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef unsigned long uLongf;
typedef void* voidpf;
typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);

struct internal_state;

// src: zlib.h
struct z_stream
{
    const Bytef* next_in;
    uInt avail_in;
    uLong total_in;
    Bytef* next_out;
    uInt avail_out;
    uLong total_out;
    const char* msg;
    internal_state* state;
    alloc_func zalloc;
    free_func zfree;
    voidpf opaque;
    int data_type;
    uLong adler;
    uLong reserved;
};

enum { Z_OK = 0, Z_STREAM_END = 1, Z_FINISH = 4, Z_BUF_ERROR = -5 };

int deflateInit_2(z_stream* strm, int level, const char* version, int stream_size);  // deflateInit_
int deflate_2(z_stream* strm, int flush);                                       // deflate
int deflateEnd_2(z_stream* strm);                                                  // deflateEnd

// src: zlib 1.2.7 compress.c
int compress2(Bytef* dest, uLongf* destLen, const Bytef* source, uLong sourceLen, int level)
{
    z_stream stream;
    int err;

    stream.next_in = source;
    stream.avail_in = (uInt)sourceLen;
    stream.next_out = dest;
    stream.avail_out = (uInt)*destLen;
    if ((uLong)stream.avail_out != *destLen) return Z_BUF_ERROR;

    stream.zalloc = (alloc_func)0;
    stream.zfree = (free_func)0;
    stream.opaque = (voidpf)0;

    err = deflateInit_2(&stream, level, "1.2.7", (int)sizeof(z_stream));
    if (err != Z_OK) return err;

    err = deflate_2(&stream, Z_FINISH);
    if (err != Z_STREAM_END) {
        deflateEnd_2(&stream);
        return err == Z_OK ? Z_BUF_ERROR : err;
    }
    *destLen = stream.total_out;

    err = deflateEnd_2(&stream);
    return err;
}
}   // namespace ns_compress2

// @f4 0x14259b450
namespace ns_compress {
// src: REASONED 0x14259b450
//
// Forwards its four arguments to the worker at 0x14259b3a0 with a trailing -1
// flag. Neither this function nor the worker it calls is named in the build's
// symbols, so both keep their addresses as names.

void compress2_2(void* a_p1, void* a_p2, void* a_p3, void* a_p4, int a_flag);

void compress_2(void* a_p1, void* a_p2, void* a_p3, void* a_p4)
{
	compress2_2(a_p1, a_p2, a_p3, a_p4, -1);
}
}   // namespace ns_compress
