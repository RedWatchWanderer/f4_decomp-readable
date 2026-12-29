// hknpCharacterState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;

class hknpCharacterState : public hkReferencedObject
{
public:
    virtual ~hknpCharacterState();
    virtual int getType() const;
    virtual void update(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &);
    virtual void change(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &);
    virtual void enterState(hknpCharacterContext &, int, const hknpCharacterInput &, hknpCharacterOutput &);
    virtual void leaveState(hknpCharacterContext &, int, const hknpCharacterInput &, hknpCharacterOutput &);
};   // 0x10
