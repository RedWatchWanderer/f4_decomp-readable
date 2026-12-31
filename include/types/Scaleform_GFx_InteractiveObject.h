// Scaleform::GFx::InteractiveObject: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_DisplayObject.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class DisplayObjectBase; class EventId; class MovieImpl; }}

namespace Scaleform { namespace GFx {
class InteractiveObject : public Scaleform::GFx::DisplayObject
{
public:
    virtual ~InteractiveObject();
    virtual bool IsFocusAllowed(Scaleform::GFx::MovieImpl *, unsigned int) const;
    virtual bool IsFocusAllowed(Scaleform::GFx::MovieImpl *, unsigned int);
    virtual bool IsTabable() const;
    virtual bool IsFocusRectEnabled() const;
    virtual bool IsFocusEnabled(int) const;
    virtual void OnFocus(int, Scaleform::GFx::InteractiveObject *, unsigned int, int);
    virtual void OnGettingKeyboardFocus(unsigned int, int);
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, int);
    virtual void *GetFocusRect(void *) const;   // returns Scaleform::Render::Rect<float>
    virtual void CloneInternalData(const Scaleform::GFx::InteractiveObject *);
    virtual void SetPause(bool);
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual bool OnCharEvent(unsigned long, unsigned int);
    virtual bool OnMouseWheelEvent(int);
    virtual void PropagateMouseEvent(const Scaleform::GFx::EventId &);
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &);
    virtual void PropagateKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual void SetDisplayCallback(void *, void *);   // void (*)(void *)
    virtual int CheckAdvanceStatus(bool);
    virtual void PropagateNoAdvanceGlobalFlag();
    virtual void PropagateNoAdvanceLocalFlag();
    virtual void PropagateFocusGroupMask(unsigned int);
    virtual unsigned int GetCurrentFrame() const;
    virtual bool GetLabeledFrame(const char *, unsigned int *, bool);
    virtual const Scaleform::String *GetFrameLabel(unsigned int, unsigned int *);
    virtual void GotoFrame(unsigned int);
    virtual unsigned int GetLoadingFrame() const;
    virtual void ExecuteFrame0Events();
    virtual bool HasLooped() const;
    virtual void SetPlayState(int);
    virtual int GetPlayState() const;
    virtual unsigned int GetCursorType() const;
    virtual void RemoveDisplayObject(Scaleform::GFx::DisplayObjectBase *);
};
}}   // namespace Scaleform::GFx
