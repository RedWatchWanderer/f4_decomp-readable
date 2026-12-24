// Functions of Umbra/QueryExt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <math.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x1428a8310
namespace ns_Umbra_QueryExt_ctor_Umbra_Tome {
void Umbra_Query_ctor_Umbra_Tome(void* apThis);

void* Umbra_QueryExt_ctor_Umbra_Tome(void* apThis)
{
	Umbra_Query_ctor_Umbra_Tome(apThis);
	return apThis;
}
}   // namespace ns_Umbra_QueryExt_ctor_Umbra_Tome

// @f4 0x1428a8330
namespace ns_Umbra_QueryExt_ctor_Umbra_TomeCollection {
void Umbra_Query_init_Umbra_TomeCollection(void* apThis);

void* Umbra_QueryExt_ctor_Umbra_TomeCollection(void* apThis)
{
	Umbra_Query_init_Umbra_TomeCollection(apThis);
	return apThis;
}
}   // namespace ns_Umbra_QueryExt_ctor_Umbra_TomeCollection

// @f4 0x1428a8350
namespace ns_Umbra_QueryExt_ctor_void {
void Umbra_Query_ctor_void(void* apThis);

void* Umbra_QueryExt_ctor_void(void* apThis)
{
	Umbra_Query_ctor_void(apThis);
	return apThis;
}
}   // namespace ns_Umbra_QueryExt_ctor_void

// @f4 0x1428b8a30
namespace ns_Umbra_QueryExt_setWorkMem {
struct Object;
void Umbra_QueryState_setWorkMem(Object* object, char* buffer, size_t size);

// Sets up the object stored (8-aligned) in storage over the buffer; 3 when a buffer comes without a size, else 0.
int Umbra_QueryExt_setWorkMem(char* storage, char* buffer, size_t size)
{
    if (buffer && !size) {
        return 3;
    }
    Object* object;
    if (!storage) {
        object = 0;
    } else {
        object = reinterpret_cast<Object*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
    }
    Umbra_QueryState_setWorkMem(object, buffer, size);
    return 0;
}
}   // namespace ns_Umbra_QueryExt_setWorkMem
