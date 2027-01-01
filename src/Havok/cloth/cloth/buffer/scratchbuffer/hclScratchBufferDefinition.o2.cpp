// Functions of Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBufferDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f898e0  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBufferDefinition.cpp:14
struct hclScratchBufferDefinition
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int m_type;
	char pad1c[0x2c];
	volatile unsigned __int64 m_triangleIndices_m_data;
	volatile unsigned int m_triangleIndices_m_size;
	volatile unsigned int m_triangleIndices_m_capacityAndFlags;
	volatile unsigned short u58;
};
extern void* hclScratchBufferDefinition_vftable[];
void hclBufferDefinition_ctor(hclScratchBufferDefinition* apThis);

hclScratchBufferDefinition* hclScratchBufferDefinition_ctor(hclScratchBufferDefinition* apThis)
{
	hclBufferDefinition_ctor(apThis);
	apThis->pVtable = hclScratchBufferDefinition_vftable;
	apThis->m_triangleIndices_m_capacityAndFlags = 0x80000000;
	apThis->m_triangleIndices_m_data = 0;
	apThis->m_triangleIndices_m_size = 0;
	apThis->m_type = 6;
	apThis->u58 = 0;
	return apThis;
}
