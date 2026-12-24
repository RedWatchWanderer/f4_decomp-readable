// Functions of Havok/behavior/custom/classes/reflections/BSiStateTaggingGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418bc700
namespace ns_BSiStateTaggingGenerator_staticClass {
extern unsigned char BSiStateTaggingGeneratorClass[];

void* BSiStateTaggingGenerator_staticClass()
{
    return BSiStateTaggingGeneratorClass;
}
}   // namespace ns_BSiStateTaggingGenerator_staticClass

// @f4 0x1418bc710
namespace ns_BSiStateTaggingStateListener_staticClass {
extern unsigned char BSiStateTaggingStateListenerClass[];

void* BSiStateTaggingStateListener_staticClass()
{
    return BSiStateTaggingStateListenerClass;
}
}   // namespace ns_BSiStateTaggingStateListener_staticClass

// @f4 0x1418bc720
namespace ns_finishLoadedObjectBSiStateTaggingGenerator {
void BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjectBSiStateTaggingGenerator(void* object)
{
    if (object != 0)
        BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjectBSiStateTaggingGenerator

// @f4 0x1418bc740
namespace ns_cleanupLoadedObjectBSiStateTaggingGenerator {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjectBSiStateTaggingGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSiStateTaggingGenerator

// @f4 0x1418bc750
namespace ns_getVtableBSiStateTaggingGenerator {
struct BSiStateTaggingGenerator
{
    uint8_t storage[0xa0];
};

void BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag(BSiStateTaggingGenerator*, int);

void* getVtableBSiStateTaggingGenerator()
{
    BSiStateTaggingGenerator u;
    BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return *(void**)&u;
}
}   // namespace ns_getVtableBSiStateTaggingGenerator

// @f4 0x1418bc780
namespace ns_finishLoadedObjectBSiStateTaggingStateListener {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSiStateTaggingStateListener_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSiStateTaggingStateListener(void* apThis)
{
	if (apThis)
		BSiStateTaggingStateListener_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSiStateTaggingStateListener

// @f4 0x1418bc7a0
namespace ns_cleanupLoadedObjectBSiStateTaggingStateListener {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSiStateTaggingStateListener(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSiStateTaggingStateListener

// @f4 0x1418bc7b0
namespace ns_getVtableBSiStateTaggingStateListener {
// Flag Havok passes while it finishes loading an object.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class BSiStateTaggingStateListener
{
public:
    BSiStateTaggingStateListener(hkFinishLoadedObjectFlag flag);

    virtual const void* getClassType() const;

    void* m_pListener;   // 0x08
    void* m_pUserData;   // 0x10
};

// src: PC_PDB_2019 0x1418bc7b0
const void* getVtableBSiStateTaggingStateListener()
{
    BSiStateTaggingStateListener object(hkFinishLoadedObjectFlag(false));
    return *(void* const*)&object;
}
}   // namespace ns_getVtableBSiStateTaggingStateListener
