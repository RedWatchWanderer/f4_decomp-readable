// Functions of Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df21b0
namespace ns_finishLoadedObjecthkpHingeLimitsDataAtoms {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpHingeLimitsDataAtoms() {
}
}   // namespace ns_finishLoadedObjecthkpHingeLimitsDataAtoms

// @f4 0x141df21c0
namespace ns_cleanupLoadedObjecthkpHingeLimitsDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpHingeLimitsDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpHingeLimitsDataAtoms

// @f4 0x141df2200
namespace ns_cleanupLoadedObjecthkpHingeLimitsData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpHingeLimitsData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpHingeLimitsData

// @f4 0x141df2210
namespace ns_getVtablehkpHingeLimitsData {
// src: PC_PDB_2019 0x141df2210

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpHingeLimitsData : public hkpConstraintData
{
public:
    hkpHingeLimitsData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xa8];
};

// src: PC_PDB_2019 0x141df2210
const void* getVtablehkpHingeLimitsData()
{
    hkpHingeLimitsData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpHingeLimitsData

// @f4 0x141df2250
namespace ns_hkpHingeLimitsData_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpHingeLimitsData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpHingeLimitsData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpHingeLimitsData_vftable;
    return apArg1;
}
}   // namespace ns_hkpHingeLimitsData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b084d0
namespace ns_init_hkpHingeLimitsDataAtomsClass {
extern unsigned char hkpHingeLimitsDataAtomsEnums[];
extern unsigned char hkpHingeLimitsData_AtomsClass_Members[];
extern unsigned char hkpHingeLimitsDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpHingeLimitsDataAtomsClass()
{
    hkClass_ctor(hkpHingeLimitsDataAtomsClass, "hkpHingeLimitsDataAtoms", 0, 144, 0, 0, hkpHingeLimitsDataAtomsEnums, 1, hkpHingeLimitsData_AtomsClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpHingeLimitsDataAtomsClass

// @f4 0x142b08540
namespace ns_init_hkpHingeLimitsDataClass {
extern unsigned char hkpHingeLimitsDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpHingeLimitsDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpHingeLimitsDataClass()
{
    hkClass_ctor(hkpHingeLimitsDataClass, "hkpHingeLimitsData", hkpConstraintDataClass, 176, 0, 0, 0, 0, hkpHingeLimitsDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpHingeLimitsDataClass

// @f4 0x142b085b0
namespace ns_init_hkpHingeLimitsDataTypeInfo {
extern const void* hkpHingeLimitsDataTypeInfo;
extern const void* hkpHingeLimitsDataTypeInfo_m_scopedName;
extern void (*hkpHingeLimitsDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpHingeLimitsDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpHingeLimitsDataTypeInfo_m_vtable;
extern unsigned __int64 hkpHingeLimitsDataTypeInfo_m_size;
extern char string_2157[];
extern char string_2158[];
void* getVtablehkpHingeLimitsData();
void finishLoadedObjecthkpHingeLimitsData_hkpHingeLimitsDataReflection();
void cleanupLoadedObjecthkpHingeLimitsData();

void init_hkpHingeLimitsDataTypeInfo()
{
	void* pResult = getVtablehkpHingeLimitsData();
	hkpHingeLimitsDataTypeInfo = string_2157;
	hkpHingeLimitsDataTypeInfo_m_scopedName = string_2158;
	hkpHingeLimitsDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpHingeLimitsData_hkpHingeLimitsDataReflection;
	hkpHingeLimitsDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpHingeLimitsData;
	hkpHingeLimitsDataTypeInfo_m_vtable = pResult;
	hkpHingeLimitsDataTypeInfo_m_size = 0xb0;
}
}   // namespace ns_init_hkpHingeLimitsDataTypeInfo
