// Functions of Havok/cloth/cloth/action/hclAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f89d90
namespace ns_hclAction_ctor_void {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* hclAction_vftable[];

Object* hclAction_ctor_void(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = hclAction_vftable;
	return apThis;
}
}   // namespace ns_hclAction_ctor_void

// @f4 0x141f89db0
namespace ns_hclAction_getSpuDispatchId {
class hclAction;

int hclAction_getSpuDispatchId(const hclAction*)
{
    return 0;
}
}   // namespace ns_hclAction_getSpuDispatchId

// @f4 0x141f89dc0
namespace ns_hclAction_isActive {
unsigned char* hclAction_isActive(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclAction_isActive
