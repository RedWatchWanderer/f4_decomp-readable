// Functions of Havok/common/serialize/data/hkDataObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419384f0
namespace ns_hkDataObject_Value_getType {
struct ArgumentList
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
    uint64_t fourth;
};

struct InterfaceObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8(void* arg, ArgumentList* result);
};

struct Context
{
    InterfaceObject* object;
    void* unk08;
};

uint64_t hkDataObject_Value_getType(Context* context)
{
    InterfaceObject* object = context->object;
    ArgumentList args;
    args.first = 0;
    args.second = 0;
    args.third = 0;
    args.fourth = 0;
    object->unkc8(context->unk08, &args);
    return args.third;
}
}   // namespace ns_hkDataObject_Value_getType

// @f4 0x141938530
namespace ns_hkDataObject_destroyMember {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
};


void hkDataObject_destroyMember(Object* apArg1)
{
    apArg1->m0->vf29();
}
}   // namespace ns_hkDataObject_destroyMember

// @f4 0x141938550
namespace ns_hkDataClass_getAllDeclaredMemberInfo {
// One declared member descriptor occupies 0x20 bytes.
struct hkDataClass_MemberInfo {
    uint8_t reserved[0x20];
};

// A (non-owning) view of the array the descriptors are written into.
struct hkArrayBase_hkDataClass_MemberInfo {
    hkDataClass_MemberInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// The implementation object behind hkDataClass.  Only the two virtual slots used
// by the function are given meaningful names; the earlier slots are unnamed.
class hkDataClassImpl {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int index, hkDataClass_MemberInfo* info) const = 0;
};

struct hkDataClass {
    hkDataClassImpl* m_impl;
};

// hkDataClass_getAllDeclaredMemberInfo: copy every declared member descriptor of a class into minfos.
void hkDataClass_getAllDeclaredMemberInfo(const hkDataClass* self, hkArrayBase_hkDataClass_MemberInfo& minfos)
{
    const int count = self->m_impl->getNumDeclaredMembers();
    for (int i = 0; i < count; ++i) {
        self->m_impl->getDeclaredMemberInfo(i, minfos.m_data + i);
    }
}
}   // namespace ns_hkDataClass_getAllDeclaredMemberInfo

// @f4 0x1419385d0
namespace ns_hkDataClass_getCinfo {
namespace hkTypeManager { struct Type; }
class hkDataWorld;

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const class hkDataClassImpl* m_owner;
    const hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

class hkDataClassImpl
{
public:
    virtual ~hkDataClassImpl() {}
    virtual hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl*) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int, hkDataClass_MemberInfo&) const = 0;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
            const char* name;
            const hkTypeManager::Type* type;
            const void* valuePtr;
        };

        const char* name;
        int version;
        const char* parent;
        hkArray<Member, hkContainerHeapAllocator> members;
    };

    void getCinfo(Cinfo& cinfo) const;

private:
    hkDataClassImpl* m_impl;
};

// src: PC_PDB_2019 0x1419385d0
void hkDataClass::getCinfo(Cinfo& cinfo) const
{
    cinfo.name = m_impl->getName();
    cinfo.version = m_impl->getVersion();
    cinfo.parent = m_impl->getParent() ? m_impl->getParent()->getName() : 0;

    int numMembers = m_impl->getNumDeclaredMembers();
    cinfo.members.setSize(numMembers);
    for (int i = 0; i < numMembers; ++i)
    {
        hkDataClass_MemberInfo msrc;
        m_impl->getDeclaredMemberInfo(i, msrc);
        Cinfo::Member& mdst = cinfo.members[i];
        const char* n = msrc.m_name;
        const hkTypeManager::Type* t = msrc.m_type;
        mdst.name = n;
        mdst.type = t;
    }
}
}   // namespace ns_hkDataClass_getCinfo

// @f4 0x141938700
namespace ns_hkDataWorld_renameClass {
class hkDataClass {
public:
    void* m_impl;
};

class hkDataWorld {
public:
    virtual void setClassVersion(hkDataClass& klass, int newVersion);
};

// src: PC_PDB_2019 0x141938700
void hkDataWorld::setClassVersion(hkDataClass& klass, int newVersion) {}
}   // namespace ns_hkDataWorld_renameClass

// @f4 0x141938710
namespace ns_hkDataWorld_removeClass {
class hkDataClass;

class hkDataWorld
{
public:
    virtual void removeClass(hkDataClass& klass);
};

// src: PC_PDB_2019 0x141938710
void hkDataWorld::removeClass(hkDataClass& klass)
{
}
}   // namespace ns_hkDataWorld_removeClass

// @f4 0x141938720
namespace ns_hkDataWorld_setClassVersion {
// src: PC_PDB_2019 0x141938720
class hkDataClass;
namespace hkTypeManager { struct Type; }
class hkDataWorld {
public:
    virtual void addClassMember(hkDataClass& klass, char const* name, hkTypeManager::Type* type, void const* valuePtr);
};

void hkDataWorld::addClassMember(hkDataClass& klass, char const* name, hkTypeManager::Type* type, void const* valuePtr) {}
}   // namespace ns_hkDataWorld_setClassVersion

// @f4 0x141938730
namespace ns_hkDataWorld_setClassParent {
struct Obj
{
    void hkDataWorld_setClassParent();
};

void Obj::hkDataWorld_setClassParent()
{
}
}   // namespace ns_hkDataWorld_setClassParent

// @f4 0x141938740
namespace ns_hkDataWorld_addClassMember {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void renameClassMember(hkDataClass& klass, const char* oldName, const char* newName);
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938740
void hkDataWorld::renameClassMember(hkDataClass& klass, const char* oldName, const char* newName)
{
}
}   // namespace ns_hkDataWorld_addClassMember

// @f4 0x141938750
namespace ns_hkDataWorld_setClassMemberDefault {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr);
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938750
void hkDataWorld::setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr)
{
}
}   // namespace ns_hkDataWorld_setClassMemberDefault

// @f4 0x141938760
namespace ns_hkDataWorld_renameClassMember {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& objectsOut) const;
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938760
void hkDataWorld::findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& objectsOut) const
{
}
}   // namespace ns_hkDataWorld_renameClassMember

// @f4 0x141938770
namespace ns_hkDataWorld_removeClassMember {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void removeClassMember(hkDataClass& klass, const char* name);
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938770
void hkDataWorld::removeClassMember(hkDataClass& klass, const char* name)
{
}
}   // namespace ns_hkDataWorld_removeClassMember

// @f4 0x141938780
namespace ns_hkDataWorld_findObjectsByBaseClass {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void castObject(hkDataObject& obj, const hkDataClass& objClass);
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938780
void hkDataWorld::castObject(hkDataObject& obj, const hkDataClass& objClass)
{
}
}   // namespace ns_hkDataWorld_findObjectsByBaseClass

// @f4 0x141938790
namespace ns_hkDataWorld_findObjectsByExactClass {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& objectsOut) const;
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938790
void hkDataWorld::findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& objectsOut) const
{
}
}   // namespace ns_hkDataWorld_findObjectsByExactClass

// @f4 0x1419387a0
namespace ns_hkDataWorld_castObject {
void hkDataWorld_castObject()
{
}
}   // namespace ns_hkDataWorld_castObject

// @f4 0x1419387b0
namespace ns_hkDataWorld_copyClassFromWorld {
struct Obj
{
    void* hkDataWorld_copyClassFromWorld();
};

void* Obj::hkDataWorld_copyClassFromWorld()
{
    return 0;
}
}   // namespace ns_hkDataWorld_copyClassFromWorld
