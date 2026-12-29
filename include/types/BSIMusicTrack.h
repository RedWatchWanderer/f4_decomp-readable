// BSIMusicTrack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool, float);
    virtual float GetDurationImpl() const;
    virtual unsigned int GetType() const;
    virtual bool TestCanPlay() const;
    virtual int GetMusicStatus() const;
    virtual void DoSetDuckingAttenuation(unsigned short);
    virtual void DoClearDucking();
    void Update();
    void Play();
    void Finish(bool, float);
    float GetDuration() const;
    int GetStatus() const;

    int eTrackStatus;   // 0x8
};   // 0x10
