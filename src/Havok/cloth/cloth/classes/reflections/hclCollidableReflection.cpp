// Functions of Havok/cloth/cloth/classes/reflections/hclCollidableReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa2d0
namespace ns_finishLoadedObjecthclCollidable {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclCollidable_vftable[];

void finishLoadedObjecthclCollidable(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclCollidable_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclCollidable

// @f4 0x141dfa300
namespace ns_cleanupLoadedObjecthclCollidable {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCollidable(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclCollidable

// @f4 0x141dfa310
namespace ns_getVtablehclCollidable {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, int flags);

class hclCollidable
{
public:
    virtual void unknown000() {}
    uint8_t unknown008[8];
    uint8_t unknown010[0x80];

    hclCollidable()
    {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(unknown010, 0);
    }
};

uint64_t getVtablehclCollidable()
{
    hclCollidable collidable;
    return *(uint64_t*)&collidable;
}
}   // namespace ns_getVtablehclCollidable

// @f4 0x141dfa340
namespace ns_hclCollidable_ctor_hkFinishLoadedObjectFlag {
extern void* hclCollidable_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hclCollidable_ctor_hkFinishLoadedObjectFlag(void** apThis)
{
	*apThis = hclCollidable_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}
}   // namespace ns_hclCollidable_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b0bf60
namespace ns_init_hclCollidableClass {
extern unsigned char hclCollidableClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclCollidableClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclCollidableClass()
{
    hkClass_ctor(hclCollidableClass, "hclCollidable", hkReferencedObjectClass_2, 144, 0, 0, 0, 0, hclCollidableClass_Members, 8, 0, 0, 0, 3);
}
}   // namespace ns_init_hclCollidableClass

// @f4 0x142b0bfd0
namespace ns_init_hclCollidableTypeInfo {
extern const void* hclCollidableTypeInfo;
extern const void* hclCollidableTypeInfo_m_scopedName;
extern void (*hclCollidableTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclCollidableTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclCollidableTypeInfo_m_vtable;
extern unsigned __int64 hclCollidableTypeInfo_m_size;
extern char str_hclCollidable[];
extern char str_hclCollidable_2[];
void* getVtablehclCollidable();
void finishLoadedObjecthclCollidable();
void cleanupLoadedObjecthclCollidable();

void init_hclCollidableTypeInfo()
{
	void* pResult = getVtablehclCollidable();
	hclCollidableTypeInfo = str_hclCollidable;
	hclCollidableTypeInfo_m_scopedName = str_hclCollidable_2;
	hclCollidableTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCollidable;
	hclCollidableTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCollidable;
	hclCollidableTypeInfo_m_vtable = pResult;
	hclCollidableTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_hclCollidableTypeInfo
