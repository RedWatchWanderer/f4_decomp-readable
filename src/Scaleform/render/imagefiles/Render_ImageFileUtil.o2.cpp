// Functions of Scaleform/render/imagefiles/Render_ImageFileUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142422fe0
namespace ns_Scaleform_Render_FileHeaderReaderImpl_ctor {
struct Item;

class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual bool v2();
    virtual void v3();
    virtual void v4();
    virtual Item* v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int v10(void* arg, int flag);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(Item* item, int flag);
};

struct Result
{
    void* value;
};

Result* Scaleform_Render_FileHeaderReaderImpl_ctor(Result* out, Object* object, void* first, uint64_t limit, void* second, uint8_t flag)
{
    out->value = 0;
    if (object && object->v2())
    {
        if (first && limit >= flag)
        {
            out->value = first;
        }
        else
        {
            Item* item = object->v5();
            int result = object->v10(second, flag);
            object->v15(item, 0);
            if (result >= flag)
                out->value = second;
        }
    }
    return out;
}
}   // namespace ns_Scaleform_Render_FileHeaderReaderImpl_ctor
