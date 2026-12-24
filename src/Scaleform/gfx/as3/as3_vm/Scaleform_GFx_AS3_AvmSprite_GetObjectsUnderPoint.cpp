#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class ArrBase_1420b1420;
struct Ptr_1420b1420;
namespace Scaleform {
class RefCountNTSImpl;
}
bool Scaleform_GFx_AS3_AvmSprite_GetObjectsUnderPoint(uint8_t *self, uint8_t *a1,uint8_t *a2);
namespace Scaleform {
class RefCountNTSImpl {
public:
    void Release() const;
};
}
class ArrBase_1420b1420 {
public:
    void InsertAt_1420b1420(unsigned __int64, ::Ptr_1420b1420 const &);
};

bool Scaleform_GFx_AS3_AvmDisplayObjContainer_GetObjectsUnderPoint(uint8_t *, uint8_t *, uint8_t *);

bool Scaleform_GFx_DrawingContext_DefPointTestLocal(uint8_t *, uint8_t *, bool, uint8_t *);

bool Scaleform_GFx_AS3_AvmSprite_GetObjectsUnderPoint(uint8_t *self, uint8_t *a1,uint8_t *a2)
{
    uint8_t *this_00;
    bool v1;
    uint8_t *this_01;
    uint8_t *home_20;

    v1 = Scaleform_GFx_AS3_AvmDisplayObjContainer_GetObjectsUnderPoint((uint8_t *)self,a1,a2);
    if ((!v1) && ((*(int64_t **)(self + 0x18))[0x24] != 0)) {
        this_01 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x18) + 0x298)))(*(int64_t **)(self + 0x18));
        v1 = Scaleform_GFx_DrawingContext_DefPointTestLocal(this_01,a2,true,*(uint8_t **)(self + 0x18));
        if (v1) {
            this_00 = *(uint8_t **)(self + 0x18);
            if (this_00 != (uint8_t *)0x0) {
                *(int *)(this_00 + 8) = *(int *)(this_00 + 8) + 1;
            }
            home_20 = this_00;
            ((::ArrBase_1420b1420 *)((uint8_t *)a1))->InsertAt_1420b1420(0, *(::Ptr_1420b1420 const *)((uint8_t *)&home_20));
            if (this_00 != (uint8_t *)0x0) {
                ((::Scaleform::RefCountNTSImpl *)(this_00))->Release();
            }
        }
    }
    return v1;
}
