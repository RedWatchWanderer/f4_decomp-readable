// Functions of bsmenu/components/BSGFxDisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x14210e2f0
namespace ns_BSGFxDisplayObjectScopedUpdate_AlignHorizontal {
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

class BSGFxDisplayObjectScopedUpdate;

class BSGFxDisplayObject
{
    friend class BSGFxDisplayObjectScopedUpdate;
protected:
    NiRect<float> GetBounds(const char* apRelativeTo) const;
};

struct DisplayInfo
{
    double X;
    char pad[0xd4 - 8];
    unsigned short VarsSet;
    char pad2[0xe0 - 0xd6];
};

class BSGFxDisplayObjectScopedUpdate
{
public:
    enum HORIZONTAL_ALIGNMENT
    {
        HA_LEFT = 0,
        HA_CENTER = 1,
        HA_RIGHT = 2
    };

    void AlignHorizontal(HORIZONTAL_ALIGNMENT eAlignment, float aX);

    BSGFxDisplayObject* RefDisplayObject;       // 0x00 (reference)
    char pad08[8];
    DisplayInfo BeginningDisplayInfo;           // 0x10
    DisplayInfo DisplayInfoUpdate;              // 0xf0
};

// src: PC_PDB_2019 0x14210e2f0
void BSGFxDisplayObjectScopedUpdate::AlignHorizontal(HORIZONTAL_ALIGNMENT eAlignment, float aX)
{
    NiRect<float> currentBounds = RefDisplayObject->GetBounds("_parent");
    float offset = 0.0f;
    switch (eAlignment)
    {
    case HA_LEFT:
        offset = aX - currentBounds.m_left;
        break;
    case HA_CENTER:
        offset = aX - (currentBounds.m_right + currentBounds.m_left) * 0.5f;
        break;
    case HA_RIGHT:
        offset = aX - currentBounds.m_right;
        break;
    }
    float newX = (float)BeginningDisplayInfo.X + offset;
    float delta = newX - (float)BeginningDisplayInfo.X;
    if ((delta < 0.0f ? -delta : delta) > 0.0001f)
    {
        DisplayInfoUpdate.VarsSet |= 1;
        DisplayInfoUpdate.X = newX;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_AlignHorizontal

// @f4 0x14210e5a0
namespace ns_BSGFxDisplayObject_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const BSGFxDisplayObject_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

class BSGFxDisplayObject
{
public:
    void* Destroy(unsigned int flags);
    void RemoveChild(const BSGFxDisplayObject& child);

private:
    const void* const* displayVtable;
    Scaleform::GFx::Value value;
    uint64_t objectState;
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
    BSGFxDisplayObject* pParentDisplayObject;
};

// src: PC_PDB_2019 0x14210e5a0 (BSGFxDisplayObject scalar deleting destructor)
void* BSGFxDisplayObject::Destroy(unsigned int flags)
{
    displayVtable = BSGFxDisplayObject_vftable;
    if (pParentDisplayObject)
        pParentDisplayObject->RemoveChild(*this);
    functions.~BSTArray();
    value.Reset();

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_BSGFxDisplayObject_scalar_deleting_dtor

// @f4 0x14210e650
namespace ns_Scaleform_GFx_Value_AttachMovie {
struct Object;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned __int64 u10;
};

void Scaleform_GFx_Value_ObjectInterface_AttachMovie(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

void Scaleform_GFx_Value_AttachMovie(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	Scaleform_GFx_Value_ObjectInterface_AttachMovie(apThis->u0, apThis->u10, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace ns_Scaleform_GFx_Value_AttachMovie
