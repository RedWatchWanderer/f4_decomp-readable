// Functions of Havok/animation/animation/classes/reflections/hkaDefaultAnimatedReferenceFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13de0
namespace ns_init_hkaDefaultAnimatedReferenceFrameClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkaDefaultAnimatedReferenceFrameClass_Members[];
extern unsigned char hkaAnimatedReferenceFrameClass[];
extern unsigned char hkaDefaultAnimatedReferenceFrameClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkaDefaultAnimatedReferenceFrameClass()
{
    hkClass_ctor(hkaDefaultAnimatedReferenceFrameClass, "hkaDefaultAnimatedReferenceFrame", hkaAnimatedReferenceFrameClass, 96,
                  0, 0, 0, 0, hkaDefaultAnimatedReferenceFrameClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaDefaultAnimatedReferenceFrameClass

// @f4 0x142b13e50
namespace ns_init_hkaDefaultAnimatedReferenceFrameTypeInfo {
extern const char* hkaDefaultAnimatedReferenceFrameTypeInfo;
extern const char* hkaDefaultAnimatedReferenceFrameTypeInfo_m_scopedName;
extern void* hkaDefaultAnimatedReferenceFrameTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaDefaultAnimatedReferenceFrameTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaDefaultAnimatedReferenceFrameTypeInfo_m_vtable;
extern unsigned __int64 hkaDefaultAnimatedReferenceFrameTypeInfo_m_size;
void* getVtablehkaDefaultAnimatedReferenceFrame();
void finishLoadedObjecthkaDefaultAnimatedReferenceFrame(void* apObject);
void cleanupLoadedObjecthkaDefaultAnimatedReferenceFrame(void* apObject);

void init_hkaDefaultAnimatedReferenceFrameTypeInfo()
{
	void* pType = getVtablehkaDefaultAnimatedReferenceFrame();
	hkaDefaultAnimatedReferenceFrameTypeInfo = "hkaDefaultAnimatedReferenceFrame";
	hkaDefaultAnimatedReferenceFrameTypeInfo_m_scopedName = "!hkaDefaultAnimatedReferenceFrame";
	hkaDefaultAnimatedReferenceFrameTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaDefaultAnimatedReferenceFrame;
	hkaDefaultAnimatedReferenceFrameTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaDefaultAnimatedReferenceFrame;
	hkaDefaultAnimatedReferenceFrameTypeInfo_m_vtable = pType;
	hkaDefaultAnimatedReferenceFrameTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hkaDefaultAnimatedReferenceFrameTypeInfo
