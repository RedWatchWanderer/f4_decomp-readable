// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedMatrixReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aead80
namespace ns_init_hkxAnimatedMatrixClass {
extern unsigned char hkxAnimatedMatrixClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAnimatedMatrixClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedMatrixClass()
{
    hkClass_ctor(hkxAnimatedMatrixClass, "hkxAnimatedMatrix", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkxAnimatedMatrixClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace ns_init_hkxAnimatedMatrixClass

// @f4 0x142aeadf0
namespace ns_init_hkxAnimatedMatrixClass_Members {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t hkxAnimatedMatrixClass_Members_1_m_enum;

void init_hkxAnimatedMatrixClass_Members()
{
    hkxAnimatedMatrixClass_Members_1_m_enum = hkxAttributeHintEnum;
}
}   // namespace ns_init_hkxAnimatedMatrixClass_Members

// @f4 0x142aeae00
namespace ns_init_hkxAnimatedMatrixTypeInfo {

extern uint64_t hkxAnimatedMatrixTypeInfo_m_size;
extern const char* hkxAnimatedMatrixTypeInfo;
extern void* hkxAnimatedMatrixTypeInfo_m_vtable;
extern const char* hkxAnimatedMatrixTypeInfo_m_scopedName;
extern void (*hkxAnimatedMatrixTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxAnimatedMatrixTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkxAnimatedMatrix();
void finishLoadedObjecthkxAnimatedMatrix();
void cleanupLoadedObjecthkxAnimatedMatrix();

// Fills a global class descriptor record.
void init_hkxAnimatedMatrixTypeInfo()
{
    void* parent = getVtablehkxAnimatedMatrix();
    hkxAnimatedMatrixTypeInfo_m_size = 0x28;
    hkxAnimatedMatrixTypeInfo = "hkxAnimatedMatrix";
    hkxAnimatedMatrixTypeInfo_m_scopedName = "!hkxAnimatedMatrix";
    hkxAnimatedMatrixTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxAnimatedMatrix;
    hkxAnimatedMatrixTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAnimatedMatrix;
    hkxAnimatedMatrixTypeInfo_m_vtable = parent;
}

}   // namespace ns_init_hkxAnimatedMatrixTypeInfo
