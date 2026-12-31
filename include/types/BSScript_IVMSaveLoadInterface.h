// BSScript::IVMSaveLoadInterface: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSStorage;
namespace BSScript { class Array; struct IHandleReaderWriter; class Object; class Stack; class Struct; class TypeInfo; }
namespace BSScript { namespace Internal { class ReadableStringTable; class ReadableTypeTable; class WritableStringTable; class WritableTypeTable; }}

namespace BSScript {
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual bool SaveGame(BSStorage &, const BSScript::IHandleReaderWriter &, bool);
    virtual bool LoadGame(const BSStorage &, const BSScript::IHandleReaderWriter &, bool &, bool &);
    virtual void MarkSaveInvalid(BSStorage &);
    virtual unsigned short GetSaveGameVersion() const;
    virtual void CleanupSave();
    virtual void CleanupLoad();
    virtual void DropAllRunningData();
    virtual unsigned __int64 GetSaveHandleForObject(const BSScript::Object *) const;
    virtual void SetSaveHandleForObject(const BSScript::Object *, unsigned __int64);
    virtual bool GetObjectBySaveHandle(unsigned __int64, void *) const;   // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> &
    virtual bool GetObjectBySaveHandle(unsigned __int64, const BSScript::TypeInfo &, void *) const;   // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> &
    virtual unsigned __int64 GetSaveHandleForStruct(const BSScript::Struct *) const;
    virtual void SetSaveHandleForStruct(const BSScript::Struct *, unsigned __int64);
    virtual bool GetStructBySaveHandle(unsigned __int64, void *) const;   // BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount> &
    virtual unsigned __int64 GetSaveHandleForArray(const BSScript::Array *) const;
    virtual void SetSaveHandleForArray(const BSScript::Array *, unsigned __int64);
    virtual bool GetArrayBySaveHandle(unsigned __int64, void *) const;   // BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount> &
    virtual bool GetStackByID(unsigned int, void *) const;   // BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount> &
    virtual BSScript::Internal::WritableStringTable &GetWritableStringTable();
    virtual const BSScript::Internal::WritableStringTable &GetWritableStringTable() const;
    virtual const BSScript::Internal::ReadableStringTable &GetReadableStringTable() const;
    virtual BSScript::Internal::WritableTypeTable &GetWritableTypeTable();
    virtual const BSScript::Internal::WritableTypeTable &GetWritableTypeTable() const;
    virtual const BSScript::Internal::ReadableTypeTable &GetReadableTypeTable() const;
    virtual bool CreateEmptyTasklet(BSScript::Stack *, void *);   // BSTSmartPointer<BSScript::Internal::CodeTasklet,BSTSmartPointerIntrusiveRefCount> &
};
}   // namespace BSScript
