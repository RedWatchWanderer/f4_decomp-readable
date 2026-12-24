// Functions of Havok/physics/internal/classes/reflections/InternalhknpCompoundShapeInternalsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae4420
namespace ns_init_hknpCompoundShapeInternalsKeyMaskClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpCompoundShapeInternalsKeyMaskClass_Members[];
extern unsigned char hknpCompoundShapeKeyMaskClass[];
extern unsigned char hknpCompoundShapeInternalsKeyMaskClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpCompoundShapeInternalsKeyMaskClass()
{
    hkClass_ctor(hknpCompoundShapeInternalsKeyMaskClass, "hknpCompoundShapeInternalsKeyMask", hknpCompoundShapeKeyMaskClass, 48,
                  0, 0, 0, 0, hknpCompoundShapeInternalsKeyMaskClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCompoundShapeInternalsKeyMaskClass

// @f4 0x142ae4490
namespace ns_init_hknpCompoundShapeInternalsKeyMaskTypeInfo {
extern const char* hknpCompoundShapeInternalsKeyMaskTypeInfo;
extern const char* hknpCompoundShapeInternalsKeyMaskTypeInfo_m_scopedName;
extern void* hknpCompoundShapeInternalsKeyMaskTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpCompoundShapeInternalsKeyMaskTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpCompoundShapeInternalsKeyMaskTypeInfo_m_vtable;
extern unsigned __int64 hknpCompoundShapeInternalsKeyMaskTypeInfo_m_size;
void* getVtablehknpCompoundShapeInternalsKeyMask();
void finishLoadedObjecthknpCompoundShapeInternalsKeyMask(void* apObject);
void cleanupLoadedObjecthknpCompoundShapeInternalsKeyMask(void* apObject);

void init_hknpCompoundShapeInternalsKeyMaskTypeInfo()
{
	void* pType = getVtablehknpCompoundShapeInternalsKeyMask();
	hknpCompoundShapeInternalsKeyMaskTypeInfo = "hknpCompoundShapeInternalsKeyMask";
	hknpCompoundShapeInternalsKeyMaskTypeInfo_m_scopedName = "!hknpCompoundShapeInternalsKeyMask";
	hknpCompoundShapeInternalsKeyMaskTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCompoundShapeInternalsKeyMask;
	hknpCompoundShapeInternalsKeyMaskTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpCompoundShapeInternalsKeyMask;
	hknpCompoundShapeInternalsKeyMaskTypeInfo_m_vtable = pType;
	hknpCompoundShapeInternalsKeyMaskTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hknpCompoundShapeInternalsKeyMaskTypeInfo

// @f4 0x142ae44f0
namespace ns_init_hknpDynamicCompoundShapeDataClass {
extern unsigned char hknpDynamicCompoundShapeDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpDynamicCompoundShapeDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDynamicCompoundShapeDataClass()
{
    hkClass_ctor(hknpDynamicCompoundShapeDataClass, "hknpDynamicCompoundShapeData", hkReferencedObjectClass_2, 56, 0, 0, 0, 0, hknpDynamicCompoundShapeDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpDynamicCompoundShapeDataClass

// @f4 0x142ae4560
namespace ns_init_hknpDynamicCompoundShapeDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpDynamicCompoundShapeData();
void finishLoadedObjecthknpDynamicCompoundShapeData();
void cleanupLoadedObjecthknpDynamicCompoundShapeData();

extern const char* hknpDynamicCompoundShapeDataTypeInfo;
extern const char* hknpDynamicCompoundShapeDataTypeInfo_m_scopedName;
extern void (*hknpDynamicCompoundShapeDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpDynamicCompoundShapeDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpDynamicCompoundShapeDataTypeInfo_m_vtable;
extern uint64_t hknpDynamicCompoundShapeDataTypeInfo_m_size;

void init_hknpDynamicCompoundShapeDataTypeInfo()
{
    void* parent = getVtablehknpDynamicCompoundShapeData();
    hknpDynamicCompoundShapeDataTypeInfo_m_size = 0x38;
    hknpDynamicCompoundShapeDataTypeInfo = "hknpDynamicCompoundShapeData";
    hknpDynamicCompoundShapeDataTypeInfo_m_scopedName = "!hknpDynamicCompoundShapeData";
    hknpDynamicCompoundShapeDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDynamicCompoundShapeData;
    hknpDynamicCompoundShapeDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDynamicCompoundShapeData;
    hknpDynamicCompoundShapeDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpDynamicCompoundShapeDataTypeInfo

// @f4 0x142ae45c0
namespace ns_init_hknpDynamicCompoundShapeTreeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpDynamicCompoundShapeTreeClass[];
extern unsigned char hkcdDynamicTreeDefaultTree32StorageClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpDynamicCompoundShapeTreeClass()
{
    hkClass_ctor(hknpDynamicCompoundShapeTreeClass, "hknpDynamicCompoundShapeTree", hkcdDynamicTreeDefaultTree32StorageClass, 0x28,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpDynamicCompoundShapeTreeClass

// @f4 0x142ae4620
namespace ns_init_hknpStaticCompoundShapeDataClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpStaticCompoundShapeDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpStaticCompoundShapeDataClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpStaticCompoundShapeDataClass()
{
    hkClass_ctor(hknpStaticCompoundShapeDataClass, "hknpStaticCompoundShapeData", hkReferencedObjectClass_2, 64,
                  0, 0, 0, 0, hknpStaticCompoundShapeDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpStaticCompoundShapeDataClass

// @f4 0x142ae4690
namespace ns_init_hknpStaticCompoundShapeDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpStaticCompoundShapeData();
extern unsigned char finishLoadedObjecthknpStaticCompoundShapeData[];
extern unsigned char cleanupLoadedObjecthknpStaticCompoundShapeData[];
extern const char* hknpStaticCompoundShapeDataTypeInfo;
extern const char* hknpStaticCompoundShapeDataTypeInfo_m_scopedName;
extern void* hknpStaticCompoundShapeDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpStaticCompoundShapeDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpStaticCompoundShapeDataTypeInfo_m_vtable;
extern uint64_t hknpStaticCompoundShapeDataTypeInfo_m_size;

void init_hknpStaticCompoundShapeDataTypeInfo()
{
    void* parent = getVtablehknpStaticCompoundShapeData();
    hknpStaticCompoundShapeDataTypeInfo_m_size = 0x40;
    hknpStaticCompoundShapeDataTypeInfo = "hknpStaticCompoundShapeData";
    hknpStaticCompoundShapeDataTypeInfo_m_scopedName = "!hknpStaticCompoundShapeData";
    hknpStaticCompoundShapeDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpStaticCompoundShapeData;
    hknpStaticCompoundShapeDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpStaticCompoundShapeData;
    hknpStaticCompoundShapeDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpStaticCompoundShapeDataTypeInfo

// @f4 0x142ae46f0
namespace ns_init_hknpStaticCompoundShapeTreeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkcdStaticTreeDefaultTreeStorage6Class[];
extern unsigned char hknpStaticCompoundShapeTreeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpStaticCompoundShapeTreeClass()
{
    hkClass_ctor(hknpStaticCompoundShapeTreeClass, "hknpStaticCompoundShapeTree", hkcdStaticTreeDefaultTreeStorage6Class, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpStaticCompoundShapeTreeClass
