#pragma once
#include "f4_common.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSWorldLocation;
class BSFixedString;
class NiPoint3;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation *Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsInSameSpaceAs(TESObjectREFR *) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR *) const;
    virtual bool IsRefAt(TESObjectREFR *) const;
    virtual float GetOrientation() const;
    virtual const NiPoint3 &GetLocationCoord() const;
    virtual TESObjectCELL *GetParentCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool GetPreferSoftPathing() const;
    virtual float GetPathingOrientAtEndTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation &) const;
    virtual bool IsSpherical() const;
    virtual void *GetAsRef(void *) const;   // returns BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    virtual bool IsValid() const;
    virtual bool IsAirborne() const;
    virtual float GetHeight() const;
    virtual void SetRadius(float);
    virtual const BSFixedString &QType() const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
};
