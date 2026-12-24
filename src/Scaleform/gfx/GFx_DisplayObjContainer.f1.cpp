// Functions of Scaleform/gfx/GFx_DisplayObjContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14220a4d0
namespace ns_Scaleform_GFx_DisplayObjContainer_PropagateScale9GridExists {
// src: PC_PDB_2019 0x14220a4d0
// Scaleform::GFx::DisplayObjContainer::PropagateScale9GridExists

namespace Scaleform {
namespace Render {
template <class T> class Rect {
public:
    T Left, Top, Right, Bottom;
    bool IsEmpty() const { return (Left >= Right) || (Top >= Bottom); }
};
} // namespace Render

namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    Scaleform::Render::Rect<float> GetScale9Grid() const;
};
class DisplayObjContainer : public DisplayObjectBase {
public:
    char pad0[0x6a - 8];
    unsigned short gridBit : 1;
    unsigned short padBits : 15;
    char pad1[0xd8 - 0x6c];
    void* m_data;
    size_t m_count;
    virtual void PropagateScale9GridExists();
};
struct Entry { DisplayObjContainer* p; char pad[8]; };
struct Idx { Entry* p; };


void DisplayObjContainer::PropagateScale9GridExists() {
    size_t i = 0;
    bool hasGrid = !(GetScale9Grid()).IsEmpty();

    if (gridBit || !hasGrid) {
        size_t n = m_count;
        if (n != 0) {
            unsigned short mask = 0xfffe;
            do {
                DisplayObjContainer* kid = ((Entry*)m_data)[i].p;
                if (gridBit || hasGrid)
                    kid->gridBit = 1;
                else
                    kid->gridBit = 0;
                typedef void (*PFN)(void*);
                PFN* vt = *(PFN**)kid;
                vt[20](kid);
                ++i;
                --n;
            } while (n != 0);
        }
    }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_PropagateScale9GridExists

// @f4 0x14220a9d0
namespace ns_Scaleform_GFx_DisplayObjContainer_SetScale9Grid {
typedef void (*Callback1V)(uint64_t);
extern uint64_t security_cookie;
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetScale9Grid(uint64_t, uint64_t);
extern void Scaleform_GFx_DisplayObjectBase_SetScale9Grid(uint64_t, uint64_t);

void Scaleform_GFx_DisplayObjContainer_SetScale9Grid(int64_t *argument1,float *argument2)
{
  bool value1;
  float *value2;
  uint8_t buffer48 [32];
  uint8_t buffer28 [16];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer48;
  value2 = (float *)Scaleform_GFx_DisplayObjectBase_GetScale9Grid((uint64_t)(argument1), (uint64_t)(buffer28));
  if ((((*argument2 == *value2) && (argument2[2] == value2[2])) && (argument2[1] == value2[1])) &&
     (argument2[3] == value2[3])) {
    value1 = false;
  }
  else {
    value1 = true;
  }
  Scaleform_GFx_DisplayObjectBase_SetScale9Grid((uint64_t)(argument1), (uint64_t)(argument2));
  if ((argument2[2] <= *argument2) || (argument2[3] <= argument2[1])) {
    *(uint16_t *)((int64_t)argument1 + 0x6a) = *(uint16_t *)((int64_t)argument1 + 0x6a) & 0xfffe;
  }
  else {
    *(uint16_t *)((int64_t)argument1 + 0x6a) = *(uint16_t *)((int64_t)argument1 + 0x6a) | 1;
  }
  if (value1) {
    ((Callback1V)(*(uint64_t *)(*argument1 + 0xa0)))((uint64_t)(argument1));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_SetScale9Grid
