// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141dfef90
namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPNTOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPNTOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPNTOperator

// @f4 0x141dfefd0
namespace ns_hclObjectSpaceSkinPNTOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclObjectSpaceSkinPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (24).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator();
    virtual ~hclObjectSpaceSkinPNTOperator();
};

hclObjectSpaceSkinPNTOperator::hclObjectSpaceSkinPNTOperator()
{
    type = 24;
}
}   // namespace ns_hclObjectSpaceSkinPNTOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b0d4d0
namespace ns_init_hclObjectSpaceSkinPNTOperatorClass {
extern unsigned char hclObjectSpaceSkinPNTOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPNTOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPNTOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPNTOperatorClass, "hclObjectSpaceSkinPNTOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclObjectSpaceSkinPNTOperatorClass

// @f4 0x142b0d540
namespace ns_init_hclObjectSpaceSkinPNTOperatorTypeInfo {
extern const void* hclObjectSpaceSkinPNTOperatorTypeInfo;
extern const void* hclObjectSpaceSkinPNTOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceSkinPNTOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceSkinPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceSkinPNTOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceSkinPNTOperatorTypeInfo_m_size;
extern char string_2231[];
extern char string_2232[];
void* getVtablehclObjectSpaceSkinPNTOperator();
void finishLoadedObjecthclObjectSpaceSkinPNTOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPNTOperator();

void init_hclObjectSpaceSkinPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPNTOperator();
	hclObjectSpaceSkinPNTOperatorTypeInfo = string_2231;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_scopedName = string_2232;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceSkinPNTOperator;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceSkinPNTOperator;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_size = 0xc0;
}
}   // namespace ns_init_hclObjectSpaceSkinPNTOperatorTypeInfo
