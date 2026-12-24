// Functions of Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae9b00
namespace ns_init_hkxIndexBufferClass {
extern unsigned char hkxIndexBufferEnums[];
extern unsigned char hkxIndexBufferClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxIndexBufferClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxIndexBufferClass()
{
    hkClass_ctor(hkxIndexBufferClass, "hkxIndexBuffer", hkReferencedObjectClass_2, 64, 0, 0, hkxIndexBufferEnums, 1, hkxIndexBufferClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxIndexBufferClass

// @f4 0x142ae9b70
namespace ns_init_hkxIndexBufferClass_Members {
extern uint64_t hkxIndexBufferIndexTypeEnum;
extern uint64_t hkxIndexBufferClass_Members_0_m_enum;

void init_hkxIndexBufferClass_Members()
{
    hkxIndexBufferClass_Members_0_m_enum = hkxIndexBufferIndexTypeEnum;
}
}   // namespace ns_init_hkxIndexBufferClass_Members

// @f4 0x142ae9b80
namespace ns_init_hkxIndexBufferTypeInfo {
extern const char* hkxIndexBufferTypeInfo;
extern const char* hkxIndexBufferTypeInfo_m_scopedName;
extern void* hkxIndexBufferTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxIndexBufferTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxIndexBufferTypeInfo_m_vtable;
extern unsigned __int64 hkxIndexBufferTypeInfo_m_size;
void* getVtablehkxIndexBuffer();
void finishLoadedObjecthkxIndexBuffer(void* apObject);
void cleanupLoadedObjecthkxIndexBuffer(void* apObject);

void init_hkxIndexBufferTypeInfo()
{
	void* pType = getVtablehkxIndexBuffer();
	hkxIndexBufferTypeInfo = "hkxIndexBuffer";
	hkxIndexBufferTypeInfo_m_scopedName = "!hkxIndexBuffer";
	hkxIndexBufferTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxIndexBuffer;
	hkxIndexBufferTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxIndexBuffer;
	hkxIndexBufferTypeInfo_m_vtable = pType;
	hkxIndexBufferTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkxIndexBufferTypeInfo
