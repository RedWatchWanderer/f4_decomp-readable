// BSTextureSet: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class BSFixedString;

class BSTextureSet : public NiObject
{
public:
    virtual ~BSTextureSet();
    virtual const BSFixedString &GetTextureFilenameFS(int) const;
    virtual const char *GetTextureFilename(int) const;
    virtual void GetTexture(int, void *, bool) const;   // NiPointer<NiTexture> &
    virtual void GetTexture(void *, int, void *, bool) const;   // const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits> > &; NiPointer<NiTexture> &
    virtual void SetTextureFilename(int, const char *);
};
