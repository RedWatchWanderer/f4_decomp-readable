// Functions of gamebryo/corelibs/nimain/win32/NiTriStripsData_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141bdb4c0  gamebryo/corelibs/nimain/win32/NiTriStripsData_Win32.cpp:23
// Source: FNV nitristripsdata_console.cpp; target lookup-table normalization.
extern unsigned int* NiPoint3_ms_pSqrtTable;
class NiPoint3
{
  public:
    float x, y, z;
    NiPoint3()
    {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}
    NiPoint3 operator-(const NiPoint3& pt) const
    {
        return NiPoint3(x - pt.x, y - pt.y, z - pt.z);
    }
    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }
    NiPoint3 Cross(const NiPoint3& pt) const
    {
        return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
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


void NiPoint3_UnitizeVectors(NiPoint3*,unsigned int,unsigned int);
struct NiTriStripsData {void* vtable;int refCount,field0c;unsigned short m_usVertices,field12;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int m_kBound_m_kCenter_x;
unsigned int m_kBound_m_kCenter_y;
unsigned int m_kBound_m_kCenter_z;
unsigned int m_kBound_m_fRadius;
NiPoint3 *m_pkVertex,*NormalA;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int VBLock_uiWriterThread;
unsigned int VBLock_uiLock;
unsigned int m_uiMaterialCRC;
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
void NiTriStripsData::NiTriStripsData_CalculateNormals()

{

    NiGeometryData_CreateNormals(true);

    unsigned short* pStripLists = m_pusStripLists;
    NiPoint3* pvertex=m_pkVertex;NiPoint3* pnormal=NormalA;

    for (unsigned short ii = 0; ii < m_usStrips; ii++)

    {

        for (unsigned short jj = 2; jj < m_pusStripLengths[ii]; jj++)

        {

            unsigned short ui0, ui1, ui2;

            if (jj % 2 == 0)

            {

                ui0 = pStripLists[jj - 2];

                ui1 = pStripLists[jj - 1];

                ui2 = pStripLists[jj];

            }

            else

            {

                ui0 = pStripLists[jj - 2];

                ui1 = pStripLists[jj];

                ui2 = pStripLists[jj - 1];

            }

            if (ui0 == ui1 || ui1 == ui2 || ui2 == ui0)

                continue;

            const NiPoint3& kVertex0 = pvertex[ui0];

            const NiPoint3& kVertex1 = pvertex[ui1];

            const NiPoint3& kVertex2 = pvertex[ui2];

            NiPoint3 e1 = kVertex1 - kVertex0;

            NiPoint3 e2 = kVertex2 - kVertex1;

            NiPoint3 normal = e1.Cross(e2);

            normal.Normalize();

            pnormal[ui0] += normal;

            pnormal[ui1] += normal;

            pnormal[ui2] += normal;

        }

        pStripLists += m_pusStripLengths[ii];

    }

    NiPoint3_UnitizeVectors(pnormal, m_usVertices, sizeof(NiPoint3));

    NiGeometryData_MarkAsChanged(2);

}
