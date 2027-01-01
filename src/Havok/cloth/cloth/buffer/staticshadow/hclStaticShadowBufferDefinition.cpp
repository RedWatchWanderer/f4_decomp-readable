// Functions of Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBufferDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f8b8a0  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBufferDefinition.cpp:14
struct hclStaticShadowBufferDefinition
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int m_type;
	char pad1c[0x2c];
	volatile unsigned __int64 m_staticPositions_m_data;
	volatile unsigned int m_staticPositions_m_size;
	volatile unsigned int m_staticPositions_m_capacityAndFlags;
	volatile unsigned __int64 m_staticNormals_m_data;
	volatile unsigned int m_staticNormals_m_size;
	volatile unsigned int m_staticNormals_m_capacityAndFlags;
	volatile unsigned __int64 m_staticTangents_m_data;
	volatile unsigned int m_staticTangents_m_size;
	volatile unsigned int m_staticTangents_m_capacityAndFlags;
	volatile unsigned __int64 m_staticBiTangents_m_data;
	volatile unsigned int m_staticBiTangents_m_size;
	volatile unsigned int m_staticBiTangents_m_capacityAndFlags;
	volatile unsigned __int64 m_triangleIndices_m_data;
	volatile unsigned int m_triangleIndices_m_size;
	volatile unsigned int m_triangleIndices_m_capacityAndFlags;
};
extern void* hclStaticShadowBufferDefinition_vftable[];
void hclBufferDefinition_ctor(hclStaticShadowBufferDefinition* apThis);

hclStaticShadowBufferDefinition* hclStaticShadowBufferDefinition_ctor(hclStaticShadowBufferDefinition* apThis)
{
	hclBufferDefinition_ctor(apThis);
	apThis->pVtable = hclStaticShadowBufferDefinition_vftable;
	apThis->m_staticPositions_m_capacityAndFlags = 0x80000000;
	apThis->m_staticPositions_m_data = 0;
	apThis->m_staticPositions_m_size = 0;
	apThis->m_staticNormals_m_data = 0;
	apThis->m_staticNormals_m_size = 0;
	apThis->m_staticNormals_m_capacityAndFlags = 0x80000000;
	apThis->m_staticTangents_m_data = 0;
	apThis->m_staticTangents_m_size = 0;
	apThis->m_staticTangents_m_capacityAndFlags = 0x80000000;
	apThis->m_staticBiTangents_m_data = 0;
	apThis->m_staticBiTangents_m_size = 0;
	apThis->m_staticBiTangents_m_capacityAndFlags = 0x80000000;
	apThis->m_triangleIndices_m_data = 0;
	apThis->m_triangleIndices_m_size = 0;
	apThis->m_triangleIndices_m_capacityAndFlags = 0x80000000;
	apThis->m_type = 8;
	return apThis;
}

// @f4 0x141f8b930  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBufferDefinition.cpp:19
void hclBufferDefinition_checkBufferValidity(void*, void*);

void* hclStaticShadowBufferDefinition_checkBufferValidity(void* apArg1, void* apArg2)
{
    hclBufferDefinition_checkBufferValidity(apArg1, apArg2);
    return apArg2;
}
