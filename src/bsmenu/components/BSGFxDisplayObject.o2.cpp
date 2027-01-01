// Functions of bsmenu/components/BSGFxDisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14210d400  bsmenu/components/BSGFxDisplayObject.cpp:131
namespace ns_BSGFxDisplayObject_RemoveChild {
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
        bool Invoke(void*, Value*, const char*, const Value*, size_t, bool) throw();
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value*, void*) throw();
    };

    Value() throw() : pObjectInterface(0), Type(0) {}

    ~Value() throw()
    {
        if (IsManaged()) {
            pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.object);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    bool IsManaged() const throw() { return (Type >> 6) & 1; }
    bool IsDisplayObject() const throw() { return (Type & 0x8f) == 10; }

    void Invoke(const char* method, Value* result, const Value* args, size_t count) throw()
    {
        pObjectInterface->Invoke(mValue.object, result, method, args, count, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    unsigned Type;
    union {
        void* object;
        int number;
    } mValue;
    void* DataAux;
};
}
}

struct BSGFxDisplayObject
{
    char pad0[8];
    char inner[1];
};

void Scaleform_GFx_Value_operator_assign(Scaleform::GFx::Value* value, const void* source) throw();

struct Display
{
    char pad0[8];
    Scaleform::GFx::Value root;

    void BSGFxDisplayObject_RemoveChild(const BSGFxDisplayObject& child);
};

void Display::BSGFxDisplayObject_RemoveChild(const BSGFxDisplayObject& arChildDisplayObject)
{
    Scaleform::GFx::Value gfxResult;
    Scaleform::GFx::Value gfxArgs;
    Scaleform_GFx_Value_operator_assign(&gfxArgs, arChildDisplayObject.inner);
    root.Invoke("removeChild", &gfxResult, &gfxArgs, 1);
}
}   // namespace ns_BSGFxDisplayObject_RemoveChild

// @f4 0x14210d590  bsmenu/components/BSGFxDisplayObject.cpp:115
namespace ns_BSGFxDisplayObject_dtor {
class GFxObjectInterface;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, void* value, void* object) throw();
void BSGFxDisplayObject_RemoveChild(void* owner, void* child) throw();
void BSTArray_dtor_BSGFxFunctionBase(void* self) throw();

class Scaleform_GFx_Value {
public:
    Scaleform_GFx_Value() throw() {}
    ~Scaleform_GFx_Value() throw()
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }

private:
    bool IsManaged() const { return (Type >> 6) & 1; }
    GFxObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
};

struct Member
{
    ~Member() throw() { BSTArray_dtor_BSGFxFunctionBase(this); }
    char data[0x18];
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    Scaleform_GFx_Value value;                 // 0x08
    char pad20[8];
    Member pFunctionsA;        // 0x28
    BSGFxDisplayObject* pParentDisplayObject;
};

BSGFxDisplayObject::~BSGFxDisplayObject()
{
    if (pParentDisplayObject)
        BSGFxDisplayObject_RemoveChild(pParentDisplayObject, this);
}
}   // namespace ns_BSGFxDisplayObject_dtor
