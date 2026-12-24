// Functions of gamebryo/corelibs/nimain/win32/NiTriStripsData_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141bdb4c0
namespace ns_NiTriStripsData_CalculateNormals {
// Source: FNV nitristripsdata_console.cpp; target lookup-table normalization.
extern unsigned int* NiPoint3_ms_pSqrtTable;
class NiPoint3_S
{
  public:
    float x, y, z;
    NiPoint3_S()
    {}
    NiPoint3_S(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}
    NiPoint3_S operator-(const NiPoint3_S& pt) const
    {
        return NiPoint3_S(x - pt.x, y - pt.y, z - pt.z);
    }
    NiPoint3_S& operator+=(const NiPoint3_S& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }
    NiPoint3_S Cross(const NiPoint3_S& pt) const
    {
        return NiPoint3_S(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
    }
    void Normalize(){
        union Bits {float f;unsigned int u;} bits;
        bits.f=x*x+y*y+z*z;
        float inverse;
        if(bits.u==0)inverse=0.0f;
        else {
            short exponent=(short)((bits.u>>23)-127);
            unsigned int mantissa=bits.u&0x7fffff;
            if(exponent&1)mantissa|=0x800000;
            bits.u=NiPoint3_ms_pSqrtTable[mantissa>>16]|((((int)exponent<<22)&(int)0xff800000)+0x3f800000);
            inverse=1.0f/bits.f;
        }
        x*=inverse;y*=inverse;z*=inverse;
    }
};


void NiPoint3_UnitizeVectors(NiPoint3_S*,unsigned int,unsigned int);
struct StripData {void* vtable;int refCount,field0c;unsigned short m_usVertices,field12;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
NiPoint3_S *m_pkVertex,*m_pkNormal;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int field78;
unsigned int field7c;
unsigned short m_usStrips,field82;unsigned int field84;unsigned short *m_pusStripLengths,*m_pusStripLists;
void NiGeometryData_CreateNormals(bool);void NiGeometryData_MarkAsChanged(int);void NiTriStripsData_CalculateNormals();};
void StripData::NiTriStripsData_CalculateNormals()

{

    NiGeometryData_CreateNormals(true);

    unsigned short* pusStripList = m_pusStripLists;
    NiPoint3_S* vertices=m_pkVertex;NiPoint3_S* normals=m_pkNormal;

    for (unsigned short usStrip = 0; usStrip < m_usStrips; usStrip++)

    {

        for (unsigned short usIndex = 2; usIndex < m_pusStripLengths[usStrip]; usIndex++)

        {

            unsigned short usIndex0, usIndex1, usIndex2;

            if (usIndex % 2 == 0)

            {

                usIndex0 = pusStripList[usIndex - 2];

                usIndex1 = pusStripList[usIndex - 1];

                usIndex2 = pusStripList[usIndex];

            }

            else

            {

                usIndex0 = pusStripList[usIndex - 2];

                usIndex1 = pusStripList[usIndex];

                usIndex2 = pusStripList[usIndex - 1];

            }

            if (usIndex0 == usIndex1 || usIndex1 == usIndex2 || usIndex2 == usIndex0)

                continue;

            const NiPoint3_S& kVertex0 = vertices[usIndex0];

            const NiPoint3_S& kVertex1 = vertices[usIndex1];

            const NiPoint3_S& kVertex2 = vertices[usIndex2];

            NiPoint3_S kEdge1 = kVertex1 - kVertex0;

            NiPoint3_S kEdge2 = kVertex2 - kVertex1;

            NiPoint3_S kNormal = kEdge1.Cross(kEdge2);

            kNormal.Normalize();

            normals[usIndex0] += kNormal;

            normals[usIndex1] += kNormal;

            normals[usIndex2] += kNormal;

        }

        pusStripList += m_pusStripLengths[usStrip];

    }

    NiPoint3_UnitizeVectors(normals, m_usVertices, sizeof(NiPoint3_S));

    NiGeometryData_MarkAsChanged(2);

}
}   // namespace ns_NiTriStripsData_CalculateNormals
