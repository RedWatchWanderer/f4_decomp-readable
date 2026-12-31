// hkcdConvexCellsTree2D: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkClass;
struct hkGeometry;

class hkcdConvexCellsTree2D
{
public:
    virtual ~hkcdConvexCellsTree2D();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void extractGeometry(hkGeometry &) const;
};
