// Scaleform::GFx::DisplayObjectBase: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { class Log; }
namespace Scaleform { namespace GFx { class CharacterDef; class EventId; class FontManager; class InteractiveObject; class MovieDefImpl; }}
namespace Scaleform { namespace Render { class FilterSet; class TreeContainer; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}

namespace Scaleform { namespace GFx {
class DisplayObjectBase
{
public:
    // src: PC_PDB_2019
    enum TopMostResult
    {
        TopMost_Found = 1,
        TopMost_FoundNothing,
        TopMost_Continue,
    };

    virtual ~DisplayObjectBase();
    virtual void *CreateRenderNode(void *, Scaleform::Render::ContextImpl::Context &) const;   // returns Scaleform::Ptr<Scaleform::Render::TreeNode>
    virtual void *GetMatrix() const;   // returns const Scaleform::Render::Matrix2x4<float> &
    virtual void SetMatrix(void *);   // const Scaleform::Render::Matrix2x4<float> &
    virtual void *GetMatrix3D() const;   // returns const Scaleform::Render::Matrix3x4<float> &
    virtual void SetMatrix3D(void *);   // const Scaleform::Render::Matrix3x4<float> &
    virtual bool GetProjectionMatrix3D(void *, bool) const;   // Scaleform::Render::Matrix4x4<float> *
    virtual void SetProjectionMatrix3D(void *);   // const Scaleform::Render::Matrix4x4<float> &
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(void *, bool) const;   // Scaleform::Render::Matrix3x4<float> *
    virtual void SetViewMatrix3D(void *);   // const Scaleform::Render::Matrix3x4<float> &
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual int GetBlendMode() const;
    virtual void SetBlendMode(int);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(void *);   // const Scaleform::Render::Rect<float> &
    virtual void PropagateScale9GridExists();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(void *);   // Scaleform::Render::Point<float> by value
    virtual void *GetProjectionCenter(void *) const;   // returns Scaleform::Render::Point<float>
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Scaleform::Render::FilterSet *);
    virtual const Scaleform::Render::FilterSet *GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
    virtual void ForceShutdown();
    virtual void *GetBounds(void *, void *) const;   // returns Scaleform::Render::Rect<float>; const Scaleform::Render::Matrix2x4<float> &
    virtual void *GetRectBounds(void *, void *) const;   // returns Scaleform::Render::Rect<float>; const Scaleform::Render::Matrix2x4<float> &
    virtual bool PointTestLocal(void *, unsigned char) const;   // const Scaleform::Render::Point<float> &
    virtual int GetTopMostMouseEntity(void *, void *);   // const Scaleform::Render::Point<float> &; Scaleform::GFx::DisplayObjectBase::TopMostDescr *
    virtual Scaleform::GFx::CharacterDef *GetCharacterDef() const;
    virtual Scaleform::GFx::MovieDefImpl *GetResourceMovieDef() const;
    virtual Scaleform::GFx::FontManager *GetFontManager() const;
    virtual Scaleform::GFx::InteractiveObject *GetTopParent(bool) const;
    virtual Scaleform::Render::TreeContainer *GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame(bool, float);
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual void OnEventLoad();
    virtual bool OnUnloading();
    virtual void OnEventUnload();
    virtual Scaleform::Log *GetLog() const;
    virtual bool IsVerboseAction() const;
    virtual bool IsUsedAsMask() const;
    virtual void SetStateChangeFlags(unsigned char);
    virtual unsigned char GetStateChangeFlags() const;
    virtual int GetType() const;
};
}}   // namespace Scaleform::GFx
