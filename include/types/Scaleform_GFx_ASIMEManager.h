// Scaleform::GFx::ASIMEManager: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace GFx { class IMEManagerBase; class InteractiveObject; class Movie; class Value; }}

namespace Scaleform { namespace GFx {
class ASIMEManager
{
public:
    virtual ~ASIMEManager();
    virtual void ShutDown();
    virtual void ASRootMovieCreated(void *);   // Scaleform::Ptr<Scaleform::GFx::Sprite> by value
    virtual void IMECommand(Scaleform::GFx::Movie *, const char *, const char *);
    virtual void BroadcastIMEConversion(const wchar_t *);
    virtual void BroadcastSwitchLanguage(const char *);
    virtual void BroadcastSetSupportedLanguages(const char *);
    virtual void BroadcastSetSupportedIMEs(const char *);
    virtual void BroadcastSetCurrentInputLanguage(const char *);
    virtual void BroadcastSetIMEName(const char *);
    virtual void BroadcastSetConversionStatus(const char *);
    virtual void BroadcastRemoveStatusWindow(const char *);
    virtual void BroadcastDisplayStatusWindow(const char *);
    virtual bool IsCandidateListLoaded() const;
    virtual bool IsTextFieldFocused() const;
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int);
    virtual Scaleform::GFx::InteractiveObject *HandleFocus(Scaleform::GFx::Movie *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *);
    virtual void OnOpenCandidateList();
    virtual bool AcquireCandidateList();
    virtual void SetIMEMoviePath(const char *);
    virtual void SetActiveMovie(Scaleform::GFx::Movie *);
    virtual void SetIMEManager(Scaleform::GFx::IMEManagerBase *);
};
}}   // namespace Scaleform::GFx
