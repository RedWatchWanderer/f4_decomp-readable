// Functions of gamebryo/corelibs/nimain/win32/NiTriShapeData_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141bdb220
namespace ns_NiTriShapeData_CalculateNormals {
extern unsigned* NiPoint3_ms_pSqrtTable;extern const float real_3f800000;
inline float ReciprocalLength(float f){unsigned* bits=reinterpret_cast<unsigned*>(&f);float reciprocal;if(*bits==0)reciprocal=0;else{short exponent=(short)((*bits>>23)-0x7f);*bits&=0x7fffff;if(exponent&1)*bits|=0x800000;exponent>>=1;*bits=NiPoint3_ms_pSqrtTable[*bits>>16]|((exponent+0x7f)<<23);reciprocal=1.0f/f;}return reciprocal;}
struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point operator-(const Point& b)const{return Point(x-b.x,y-b.y,z-b.z);}Point Cross(const Point& b)const{return Point(y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x);}void Unitize(){float r=ReciprocalLength(x*x+y*y+z*z);x*=r;y*=r;z*=r;}void operator+=(const Point& b){x+=b.x;y+=b.y;z+=b.z;}};
void NiPoint3_UnitizeVectors(Point*,unsigned,unsigned);
struct Triangle{unsigned short a,b,c;};
struct Object{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual unsigned short GetVertexCount();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual unsigned short GetTriangleCount();char fields8[0x28];Point* positions;Point* normals;char fields40[0x48];unsigned short* triangles;void NiGeometryData_CreateNormals(bool);void NiGeometryData_MarkAsChanged(unsigned);void NiTriShapeData_CalculateNormals();};
void Object::NiTriShapeData_CalculateNormals(){NiGeometryData_CreateNormals(true);unsigned short* triangle=triangles;unsigned short count=GetTriangleCount();Point* vertices=positions;Point* outputs=normals;for(unsigned short i=0;i<count;++i){unsigned short a=*triangle++,b=*triangle++,c=*triangle++;Point edge=vertices[b]-vertices[a];Point edge2=vertices[c]-vertices[b];Point normal=edge.Cross(edge2);normal.Unitize();outputs[a]+=normal;outputs[b]+=normal;outputs[c]+=normal;}NiPoint3_UnitizeVectors(outputs,GetVertexCount(),12);NiGeometryData_MarkAsChanged(2);}
}   // namespace ns_NiTriShapeData_CalculateNormals
