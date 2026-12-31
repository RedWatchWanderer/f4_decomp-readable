#pragma once
#include "f4_common.h"

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual bool Matches(const BSISoundCategory *, bool) const;
    virtual float GetCategoryVolume() const;
    virtual void SetCategoryVolume(float);
    virtual float GetCategoryFrequency() const;
    virtual void SetCategoryFrequency(float);
    virtual unsigned short GetCategoryAttenuation(int) const;
    virtual void SetCategoryAttenuation(int, unsigned short);
    virtual bool CategoryPaused() const;
    virtual void SetCategoryPaused(bool, bool);
    virtual bool CategoryMute() const;
    virtual void SetCategoryMute(bool, bool);
    virtual float GetMinFrequencyMult() const;
    virtual bool GetBlockSpeedChange() const;
    virtual bool GetSkipOPMOverrides() const;
    virtual const char *GetDebugID() const;
};
