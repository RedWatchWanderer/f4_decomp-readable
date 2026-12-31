#pragma once
#include "f4_common.h"

class BSFixedString;
class BSStorage;
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
    virtual unsigned int GetKey() const;
    virtual const BSFixedString &GetName() const;
    virtual BSIAudioEffectParameters *Clone() const;
    virtual bool IsEqual(const BSIAudioEffectParameters &) const;
    virtual unsigned int QSerializationSize() const;
    virtual bool Serialize(BSStorage &) const;
    virtual bool Deserialize(const BSStorage &);
};
