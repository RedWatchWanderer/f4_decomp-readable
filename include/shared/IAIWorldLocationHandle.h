#pragma once
#include "f4_common.h"

class BSFixedString;
class AIWorldLocationContext;
class IAIWorldLocation;
class PackageLocation;
class TESObjectREFR;
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation *AllocateLocation(AIWorldLocationContext &) const;
    virtual const PackageLocation *GetAsPackageLocation() const;
    virtual bool IsRefAtLocation(AIWorldLocationContext &, TESObjectREFR *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QTypeS();
};
