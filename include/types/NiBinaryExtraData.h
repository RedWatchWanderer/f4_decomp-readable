// NiBinaryExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class NiObject;
class NiRTTI;
class NiStream;

class NiBinaryExtraData : public NiExtraData
{
public:
    virtual ~NiBinaryExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    static NiObject *CreateObject();

    char *m_pcBinaryData;   // 0x18
    unsigned int m_uiSize;   // 0x20
};   // 0x28
