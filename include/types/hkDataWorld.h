// hkDataWorld: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct _hkDataObject_MemberHandle;
class hkDataArrayImpl;
class hkDataClass;
class hkDataClassImpl;
struct hkDataClass_MemberInfo;
class hkDataObject;
class hkDataObjectImpl;
struct hkDataObject_Handle;
class hkTypeManager;

class hkDataWorld : public hkReferencedObject
{
public:
    virtual ~hkDataWorld();
    virtual hkDataClassImpl *newClass(void *);   // const hkDataClass::Cinfo &
    virtual hkDataObjectImpl *newObject(const hkDataClass &, bool) const;
    virtual hkDataArrayImpl *newArray(hkDataObject &, const _hkDataObject_MemberHandle *, const hkDataClass_MemberInfo &) const;
    virtual void *getType(void *) const;   // returns hkEnum<enum hkDataWorld::DataWorldType,int>
    virtual hkDataObject getContents() const;
    virtual void findAllClasses(void *) const;   // hkArray<hkDataClassImpl *,hkContainerTempAllocator> &
    virtual hkDataClassImpl *findClass(const char *) const;
    virtual hkDataObject findObject(const hkDataObject_Handle &) const;
    virtual hkTypeManager &getTypeManager();
    virtual void renameClass(hkDataClass &, const char *);
    virtual void removeClass(hkDataClass &);
    virtual void setClassVersion(hkDataClass &, int);
    virtual void setClassParent(hkDataClass &, hkDataClass &);
    virtual void addClassMember(hkDataClass &, const char *, void *, const void *);
    virtual void setClassMemberDefault(hkDataClass &, const char *, const void *);
    virtual void renameClassMember(hkDataClass &, const char *, const char *);
    virtual void removeClassMember(hkDataClass &, const char *);
    virtual void findObjectsByBaseClass(const char *, void *) const;   // hkArray<hkDataObjectImpl *,hkContainerTempAllocator> &
    virtual void findObjectsByExactClass(const char *, void *) const;   // hkArray<hkDataObjectImpl *,hkContainerTempAllocator> &
    virtual void castObject(hkDataObject &, const hkDataClass &);
    virtual hkDataClassImpl *copyClassFromWorld(const char *, const hkDataWorld &);
    void addClassMemberTypeExpression(hkDataClass &, const char *, const char *, const char *, const void *);
};   // 0x10
