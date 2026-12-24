// Functions of Scaleform/render/Render_Context in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14213de50
namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_ctor
