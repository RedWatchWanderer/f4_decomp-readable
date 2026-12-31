// BSScript::IVMObjectBindInterface: struct
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSFixedString;

namespace BSScript {
struct IVMObjectBindInterface
{
    virtual ~IVMObjectBindInterface();
    virtual unsigned __int64 GetBoundHandle(void *) const;   // const BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> &
    virtual bool TypeCanBeBound(const BSFixedString &, unsigned __int64);
    virtual void BindObject(void *, unsigned __int64, bool);   // const BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> &
    virtual void HandleLoadedBinding(void *, unsigned __int64, bool);   // const BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> &
    virtual void RemoveAllBoundObjects(unsigned __int64);
    virtual void RemoveAllDiskLoadedBoundObjects(unsigned __int64);
    virtual void HandleCObjectDeletion(unsigned __int64);
    virtual void UnbindObject(void *);   // const BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> &
    virtual bool CreateObject(const BSFixedString &, unsigned int, void *);   // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> &
    virtual bool InitObjectProperties(void *, void *, unsigned int, bool);   // const BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> &; const BSTScrapHashMap<BSFixedString,BSScript::Variable> &
};
}   // namespace BSScript
