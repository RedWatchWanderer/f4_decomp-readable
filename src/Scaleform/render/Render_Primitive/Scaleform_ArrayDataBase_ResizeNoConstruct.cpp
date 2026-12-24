#include "f4_common.h"

namespace Scaleform {
class RefCountNTSImpl;
}
void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_Primitive(uint8_t *self,uint8_t *a1,uint64_t a2);
namespace Scaleform {
class RefCountNTSImpl {
public:
    void Release() const;
};
}

void Scaleform_ArrayDataBase_Reserve_Render_Primitive(uint8_t *, uint8_t *, uint64_t);

void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_Primitive(uint8_t *self,uint8_t *a1,uint64_t a2)
{
    uint64_t *v1;
    int64_t v2;

    if (a2 < *(uint64_t *)(self + 8)) {
        v2 = *(uint64_t *)(self + 8) - a2;
        v1 = (uint64_t *)(*(int64_t *)self + -0x38 + (v2 + a2) * 0x38);
        for (; v2 != 0; v2 = v2 + -1) {
            if ((uint8_t *)*v1 != (uint8_t *)0x0) {
                ((::Scaleform::RefCountNTSImpl *)((uint8_t *)*v1))->Release();
            }
            v1 = v1 + -7;
        }
        if (a2 < *(uint64_t *)(self + 0x10) >> 1) {
            Scaleform_ArrayDataBase_Reserve_Render_Primitive(self,a1,a2);
        }
        *(uint64_t *)(self + 8) = a2;
    }
    else if (a2 > *(uint64_t *)(self + 0x10)) {
        Scaleform_ArrayDataBase_Reserve_Render_Primitive(self,a1,(a2 >> 2) + a2);
        *(uint64_t *)(self + 8) = a2;
    }
    else {
        *(uint64_t *)(self + 8) = a2;
    }
    return;
}
