// Functions of Havok/cloth/cloth/buffer/shadow/hclShadowBufferDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f89c80
namespace ns_hclShadowBufferDefinition_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned int u58;
};
extern void* hclShadowBufferDefinition_vftable[];
void hclBufferDefinition_ctor_void(Object* apThis);

Object* hclShadowBufferDefinition_ctor_void(Object* apThis)
{
	hclBufferDefinition_ctor_void(apThis);
	apThis->pVtable = hclShadowBufferDefinition_vftable;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u18 = 7;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace ns_hclShadowBufferDefinition_ctor_void

// @f4 0x141f89cd0
namespace ns_hclShadowBufferDefinition_checkBufferValidity {
void hclBufferDefinition_checkBufferValidity(void*, void*);

void* hclShadowBufferDefinition_checkBufferValidity(void* apArg1, void* apArg2)
{
    hclBufferDefinition_checkBufferValidity(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hclShadowBufferDefinition_checkBufferValidity
