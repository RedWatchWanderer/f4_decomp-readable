// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfcea0
namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator {
extern const void* hclOperator_vftable[];
extern const void* hclObjectSpaceMeshMeshDeformPNOperator_vftable[];

struct OperatorName
{
    void* value;
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(OperatorName* name) throw();

struct ClothOperator
{
    const void* dispatch;
    int32_t references;
    uint32_t memoryFlags;
    OperatorName name;
    uint32_t deformFlags;

    ClothOperator() throw()
    {
        dispatch = hclOperator_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&name);
        dispatch = hclObjectSpaceMeshMeshDeformPNOperator_vftable;
        deformFlags = 0x1f;
    }
};

void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator(void* storage)
{
    if (storage)
        new (storage) ClothOperator;
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator

// @f4 0x141dfcee0
namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator

// @f4 0x141dfcef0
namespace ns_getVtablehclObjectSpaceMeshMeshDeformPNOperator {
// Havok class reflection: builds a throw-away instance in finish-loading mode on the stack and returns the
// vtable pointer it was given, so the registry can bind loaded objects to the class.

struct hkFinishLoadedObjectFlag
{
	hkFinishLoadedObjectFlag() :
		finishing(0)
	{
	}

	int32_t finishing;  // 00
};

struct hkStringPtr
{
	const char* stringAndFlag;  // 00
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(hkStringPtr* a_string, hkFinishLoadedObjectFlag a_flag);

class hclOperator
{
public:
	hclOperator(hkFinishLoadedObjectFlag a_flag)
	{
		hkStringPtr_ctor_hkFinishLoadedObjectFlag(&name, a_flag);
	}

	virtual void getClassType();

	uint32_t memSizeAndFlags;  // 08
	hkStringPtr name;          // 10
	uint32_t operatorID;       // 18
	uint32_t type;             // 1C
};

class hclObjectSpaceMeshMeshDeformPNOperator : public hclOperator
{
public:
	hclObjectSpaceMeshMeshDeformPNOperator(hkFinishLoadedObjectFlag a_flag) :
		hclOperator(a_flag)
	{
	}

	virtual void getClassType();

	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
	uint64_t unkC8;  // C8
};

// src: Havok class reflection boilerplate (getVtable<class>), class from RTTI
const void* getVtablehclObjectSpaceMeshMeshDeformPNOperator()
{
	hkFinishLoadedObjectFlag flag;
	hclObjectSpaceMeshMeshDeformPNOperator instance(flag);
	return *reinterpret_cast<void**>(&instance);
}
}   // namespace ns_getVtablehclObjectSpaceMeshMeshDeformPNOperator

// @f4 0x142b0ce00
namespace ns_init_hclObjectSpaceMeshMeshDeformPNOperatorClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclObjectSpaceMeshMeshDeformPNOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNOperatorClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclObjectSpaceMeshMeshDeformPNOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNOperatorClass, "hclObjectSpaceMeshMeshDeformPNOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 0xc8,
                  0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclObjectSpaceMeshMeshDeformPNOperatorClass

// @f4 0x142b0ce70
namespace ns_init_hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo {
uint64_t getVtablehclObjectSpaceMeshMeshDeformPNOperator_hclObjectSpaceMeshMeshDeformPNOperatorRe(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char string_2219[];
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_size;
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo;
extern unsigned char string_2220[];
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_vtable;
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_scopedName;
extern unsigned char finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator[];
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_finishLoadedObjectFunction;
extern unsigned char cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator[];
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_cleanupLoadedObjectFunction;

uint64_t init_hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = getVtablehclObjectSpaceMeshMeshDeformPNOperator_hclObjectSpaceMeshMeshDeformPNOperatorRe(arg1, arg2, arg3, arg4);
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_size = 0xc8;
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo = reinterpret_cast<uintptr_t>(string_2219);
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_vtable = value1;
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_scopedName = reinterpret_cast<uintptr_t>(string_2220);
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_finishLoadedObjectFunction = reinterpret_cast<uintptr_t>(finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator);
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_m_cleanupLoadedObjectFunction = reinterpret_cast<uintptr_t>(cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator);
    return value1;
}
}   // namespace ns_init_hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo
