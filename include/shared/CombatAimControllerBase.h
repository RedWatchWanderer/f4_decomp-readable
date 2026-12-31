#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);

    uint32_t uiUnknown08;                           // 0x08 meaning unknown
};
