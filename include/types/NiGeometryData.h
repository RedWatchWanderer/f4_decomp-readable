// NiGeometryData: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiTriShapeData;
class NiTriStripsData;

class NiGeometryData : public NiObject
{
public:
    virtual ~NiGeometryData();
    virtual void SetActiveVertexCount(unsigned short);
    virtual unsigned short GetActiveVertexCount() const;
    virtual NiTriStripsData *IsTriStripsData();
    virtual NiTriShapeData *IsTriShapeData();
    virtual void CalculateNormals();
};
