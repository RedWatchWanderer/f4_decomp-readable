// Scaleform::GFx::ASMovieRootBase: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { class AmpMovieObjectDesc; class Log; class MemoryHeap; class String; }
namespace Scaleform { namespace GFx { class ASString; class ASStringManager; class AccelerometerEvent; class AppLifecycleEvent; class DisplayObjContainer; class DisplayObject; class EventId; class FunctionHandler; class GeolocationEvent; class InputEventsQueueEntry; class InteractiveObject; class LoadQueueEntry; class LoadStates; class MemoryContext; class MouseState; class MovieDefImpl; class MovieDefRootNode; class MovieImpl; class OrientationEvent; struct ProcessFocusKeyInfo; class Value; }}
namespace Scaleform { namespace Render { namespace Text { class Allocator; }}}

namespace Scaleform { namespace GFx {
class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(Scaleform::GFx::MovieImpl *);
    virtual void AdvanceFrame(bool);
    virtual void ChangeMouseCursorType(unsigned int, unsigned int);
    virtual bool CheckAvm();
    virtual void ClearDisplayList();
    virtual Scaleform::GFx::MovieDefRootNode *CreateMovieDefRootNode(Scaleform::MemoryHeap *, Scaleform::GFx::MovieDefImpl *, bool);
    virtual void DoActions();
    virtual Scaleform::GFx::InteractiveObject *FindTarget(const Scaleform::GFx::ASString &) const;
    virtual void ForceCollect(unsigned int);
    virtual void ForceEmergencyCollect();
    virtual void SuspendGC(bool);
    virtual void ScheduleGC(unsigned int);
    virtual void GenerateMouseEvents(unsigned int);
    virtual void GenerateTouchEvents(unsigned int);
    virtual void GenerateGestureEvents(Scaleform::GFx::InteractiveObject *, unsigned int, void *, void *, void *, float, unsigned int);   // const Scaleform::Render::Point<float> &; const Scaleform::Render::Point<float> &; const Scaleform::Render::Point<float> &
    virtual Scaleform::GFx::DisplayObjContainer *GetRootMovie(Scaleform::GFx::DisplayObject *) const;
    virtual bool Init(Scaleform::GFx::MovieDefImpl *);
    virtual void NotifyMouseEvent(const Scaleform::GFx::InputEventsQueueEntry *, const Scaleform::GFx::MouseState &, int);
    virtual void NotifyOnResize();
    virtual void NotifyQueueSetFocus(Scaleform::GFx::InteractiveObject *, unsigned int, int);
    virtual void NotifyTransferFocus(Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, unsigned int);
    virtual bool NotifyOnFocusChange(Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, unsigned int, int, Scaleform::GFx::ProcessFocusKeyInfo *);
    virtual void NotifyGamePadAnalogEvent(const Scaleform::GFx::EventId *);
    virtual void NotifyStatusEvent(const Scaleform::GFx::EventId *);
    virtual void NotifyAccelerometerEvent(const Scaleform::GFx::EventId *, int);
    virtual void NotifyGeolocationEvent(const Scaleform::GFx::EventId *, int);
    virtual void OnMovieFocus(bool);
    virtual void OnNextFrame();
    virtual void OnDeviceOrientationChanged(const Scaleform::GFx::OrientationEvent &);
    virtual void OnAppLifecycleEvent(const Scaleform::GFx::AppLifecycleEvent &);
    virtual void OnAccelerometerEvent(const Scaleform::GFx::AccelerometerEvent &);
    virtual void OnGeolocationEvent(const Scaleform::GFx::GeolocationEvent &);
    virtual void PrintObjectsReport(unsigned long, Scaleform::Log *, const char *);
    virtual void GetObjectsTree(void *, Scaleform::MemoryHeap *);   // Scaleform::Array<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,2,Scaleform::ArrayDefaultPolicy> *
    virtual Scaleform::AmpMovieObjectDesc *GetDisplayObjectsTree(Scaleform::MemoryHeap *) const;
    virtual void ProcessLoadQueueEntry(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::LoadStates *);
    virtual void ProcessLoadVarsMT(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::LoadStates *, const Scaleform::String &, unsigned __int64, bool);
    virtual void ProcessLoadBinaryMT(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::LoadStates *, void *, unsigned __int64, bool);   // const Scaleform::ArrayPOD<unsigned char,2,Scaleform::ArrayDefaultPolicy> &
    virtual void RegisterAuxASClasses();
    virtual void ResolveStickyVariables(Scaleform::GFx::InteractiveObject *);
    virtual void SetExternalInterfaceRetVal(const Scaleform::GFx::Value &);
    virtual void SetMemoryParams(unsigned int, unsigned int);
    virtual void Shutdown();
    virtual void CreateString(Scaleform::GFx::Value *, const char *);
    virtual void CreateStringW(Scaleform::GFx::Value *, const wchar_t *);
    virtual void CreateObject(Scaleform::GFx::Value *, const char *, const Scaleform::GFx::Value *, unsigned int);
    virtual void CreateArray(Scaleform::GFx::Value *);
    virtual void CreateFunction(Scaleform::GFx::Value *, Scaleform::GFx::FunctionHandler *, void *);
    virtual bool SetVariable(const char *, const Scaleform::GFx::Value &, int);
    virtual bool GetVariable(Scaleform::GFx::Value *, const char *) const;
    virtual bool SetVariableArray(int, const char *, unsigned int, const void *, unsigned int, int);
    virtual bool SetVariableArraySize(const char *, unsigned int, int);
    virtual unsigned int GetVariableArraySize(const char *);
    virtual bool GetVariableArray(int, const char *, unsigned int, void *, unsigned int);
    virtual bool IsAvailable(const char *) const;
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int);
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const char *, ...);
    virtual bool InvokeArgs(const char *, Scaleform::GFx::Value *, const char *, char *);
    virtual Scaleform::GFx::MemoryContext *GetMemoryContext() const;
    virtual Scaleform::GFx::ASStringManager *GetStringManager() const;
    virtual Scaleform::Render::Text::Allocator *GetTextAllocator();
};
}}   // namespace Scaleform::GFx
