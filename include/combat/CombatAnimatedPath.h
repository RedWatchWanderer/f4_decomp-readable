// CombatAnimatedPath: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPath.h"
#include "shared/CombatFlagsT.h"
#include "NiPoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingLocation;
class BSPathingRequest;
class CombatPathingRequest;
class NiPoint3;

class CombatAnimatedPath : public CombatPath
{
public:
    CombatAnimatedPath(Actor *, const NiPoint3 &, CombatFlagsT<__int64>);
    CombatAnimatedPath();
    virtual ~CombatAnimatedPath();
    virtual void Update();
    virtual bool GetPathDestination(BSPathingLocation &) const;
    virtual void *GetPathDestination(unsigned int);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    virtual unsigned int GetPathType() const;
    virtual unsigned int GetRequestType() const;
    static unsigned int GetClassType();
protected:
    virtual CombatPathingRequest *GetRequest() const;
    virtual BSPathingRequest *GetPathingRequest() const;
    virtual void UpdateDestination();
    virtual void SetupDestination();
    virtual void SetupRequest();
    virtual bool StartRequest();
    virtual bool QueueRequest();
    virtual bool BuildPath();
    virtual CombatPathingRequest *CreateRequest();
    virtual CombatPathingRequest *CloneRequest();
    virtual void *GetPathRequest(unsigned int);

public:
    NiPoint3 Destination;   // 0x40
};   // 0x50
