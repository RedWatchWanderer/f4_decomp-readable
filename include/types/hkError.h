// hkError: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkBool;
class hkClass;

class hkError
{
public:
    virtual ~hkError();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual int message(int, int, const char *, const char *, int);
    virtual void setEnabled(int, hkBool);
    virtual hkBool isEnabled(int);
    virtual void setMinimumMessageLevel(int);
    virtual int getMinimumMessageLevel();
    virtual void enableAll();
    virtual void sectionBegin(int, const char *);
    virtual void sectionEnd();
};
