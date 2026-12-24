// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea1c0
namespace ns_finishLoadedObjecthkcdSimdTreeNode {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdSimdTreeNode() {
}
}   // namespace ns_finishLoadedObjecthkcdSimdTreeNode

// @f4 0x141dea1d0
namespace ns_cleanupLoadedObjecthkcdSimdTreeNode {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdSimdTreeNode() {
}
}   // namespace ns_cleanupLoadedObjecthkcdSimdTreeNode

// @f4 0x141dea1e0
namespace ns_finishLoadedObjecthkcdSimdTree {
void hkcdSimdTree_ctor(void* object);

void finishLoadedObjecthkcdSimdTree(void* object)
{
    if (object != 0)
        hkcdSimdTree_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkcdSimdTree

// @f4 0x141dea200
namespace ns_cleanupLoadedObjecthkcdSimdTree {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdSimdTree(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdSimdTree

// @f4 0x141dea210
namespace ns_getVtablehkcdSimdTree {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkcdSimdTree {
public:
    hkcdSimdTree(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // +0x00
    unsigned char m_treeState[0x18]; // +0x08
};

// src: PC_PDB_2019 0x141dea210
void* getVtablehkcdSimdTree()
{
    hkcdSimdTree obj(hkFinishLoadedObjectFlag(0));
    return obj.m_vtable;
}
}   // namespace ns_getVtablehkcdSimdTree

// @f4 0x142b02170
namespace ns_init_hkcdSimdTreeClass {
extern unsigned char hkcdSimdTreeClass_Members[];
extern unsigned char hkcdSimdTreeClass[];
extern unsigned char hkBaseObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkcdSimdTreeClass()
{
    hkClass_ctor(hkcdSimdTreeClass, "hkcdSimdTree", hkBaseObjectClass_2, 24, 0, 0, 0, 0, hkcdSimdTreeClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkcdSimdTreeClass

// @f4 0x142b021e0
namespace ns_init_hkcdSimdTreeNodeClass {
extern unsigned char hkcdSimdTreeNodeEnums[];
extern unsigned char hkcdSimdTree_NodeClass_Members[];
extern unsigned char hkcdSimdTreeNodeClass[];
extern unsigned char hkcdFourAabbClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdSimdTreeNodeClass()
{
    hkClass_ctor(hkcdSimdTreeNodeClass, "hkcdSimdTreeNode", hkcdFourAabbClass, 112, 0, 0, hkcdSimdTreeNodeEnums, 1, hkcdSimdTree_NodeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdSimdTreeNodeClass

// @f4 0x142b02250
namespace ns_init_hkcdSimdTreeTypeInfo {
extern const char* hkcdSimdTreeTypeInfo;
extern const char* hkcdSimdTreeTypeInfo_m_scopedName;
extern void* hkcdSimdTreeTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdSimdTreeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdSimdTreeTypeInfo_m_vtable;
extern unsigned __int64 hkcdSimdTreeTypeInfo_m_size;
void* getVtablehkcdSimdTree_InternalhkcdSimdTreeReflection();
void finishLoadedObjecthkcdSimdTree(void* apObject);
void cleanupLoadedObjecthkcdSimdTree(void* apObject);

void init_hkcdSimdTreeTypeInfo()
{
	void* pType = getVtablehkcdSimdTree_InternalhkcdSimdTreeReflection();
	hkcdSimdTreeTypeInfo = "hkcdSimdTree";
	hkcdSimdTreeTypeInfo_m_scopedName = "!hkcdSimdTree";
	hkcdSimdTreeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdSimdTree;
	hkcdSimdTreeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdSimdTree;
	hkcdSimdTreeTypeInfo_m_vtable = pType;
	hkcdSimdTreeTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkcdSimdTreeTypeInfo
