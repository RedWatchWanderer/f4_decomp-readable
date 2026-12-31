// NiTriBasedGeomData: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/NiGeometryData.h"

class NiTriBasedGeomData : public NiGeometryData
{
public:
    virtual ~NiTriBasedGeomData();
    virtual void SetActiveTriangleCount(unsigned short);
    virtual unsigned short GetActiveTriangleCount() const;
    virtual void GetTriangleIndices(unsigned short, unsigned short &, unsigned short &, unsigned short &) const;
    virtual void GetStripData(unsigned short &, const unsigned short *&, const unsigned short *&, unsigned int &) const;
};
