// hkFileSystem: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkClass;

class hkFileSystem
{
public:
    virtual ~hkFileSystem();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void *openReader(void *, const char *, int);   // returns hkRefNew<hkStreamReader>
    virtual void *openWriter(void *, const char *, int);   // returns hkRefNew<hkStreamWriter>
    virtual int remove(const char *);
    virtual int mkdir(const char *);
    virtual int stat(const char *, void *);   // hkFileSystem::Entry &
    virtual void *createIterator(void *, const char *, const char *);   // returns hkRefNew<hkFileSystem::Iterator::Impl>
};
