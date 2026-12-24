#include "f4_common.h"
#include <new>
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned alignment, bool aligned);
    void Deallocate(void* pointer, bool aligned);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*);
inline MemoryManager& GetHeap() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}
inline void* operator new(size_t bytes) { return GetHeap().Allocate(bytes, 0, false); }
inline void operator delete(void* pointer) { GetHeap().Deallocate(pointer, false); }
#include <vector>
// src: PC_PDB_2019 0x142933380
struct ByteVector : std::vector<unsigned char> {
    void std_vector_unsigned_char_std_allocator_unsigned_char_Reallocate(size_type count);
};
void ByteVector::std_vector_unsigned_char_std_allocator_unsigned_char_Reallocate(size_type count) {
    pointer buffer = _Getal().allocate(count);
    _Umove(_Myfirst, _Mylast, buffer);
    size_type oldSize = size();
    if (_Myfirst) {
        _Destroy(_Myfirst, _Mylast);
        _Getal().deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Orphan_all();
    _Myend = buffer + count;
    _Mylast = buffer + oldSize;
    _Myfirst = buffer;
}
