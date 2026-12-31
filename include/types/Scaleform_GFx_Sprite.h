// Scaleform::GFx::Sprite: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_DisplayObjContainer.h"

namespace Scaleform { namespace GFx { class ASString; }}

namespace Scaleform { namespace GFx {
class Sprite : public Scaleform::GFx::DisplayObjContainer
{
public:
    virtual ~Sprite();
    virtual void SetName(const Scaleform::GFx::ASString &);
    virtual void OnEventXmlsocketOnxml();
    virtual void OnEventIntervalTimer();
    virtual void OnEventLoadProgress();
    virtual void OnIntervalTimer(void *);
};
}}   // namespace Scaleform::GFx
