// GameScript::Internal::LOSEventData: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSFixedString;
class BSStorage;
namespace BSScript { class ErrorLogger; struct IHandleReaderWriter; struct IObjectHandlePolicy; class IVMSaveLoadInterface; class IVirtualMachine; }

namespace GameScript { namespace Internal {
class LOSEventData
{
public:
    // src: PC_PDB_2019
    enum DataType
    {
        DATA_TYPE_DETECTION,
        DATA_TYPE_DIRECT,
        DATA_TYPE_COUNT,
    };

    virtual ~LOSEventData();
    virtual bool Update(bool &, const BSScript::IObjectHandlePolicy &, void *);   // const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *)> &
    virtual int LOSType() const;
    virtual void PreSave(BSScript::IVMSaveLoadInterface &) const;
    virtual bool Save(BSStorage &, const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &) const;
    virtual void ConvertToLogMessage(BSFixedString &, const BSScript::IObjectHandlePolicy &) const;
    virtual void DumpToLogIfMatches(const char *, unsigned __int64, const BSFixedString &, const BSScript::IObjectHandlePolicy &, BSScript::ErrorLogger &) const;
    virtual bool Load(const BSStorage &, const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const unsigned short, BSScript::IVirtualMachine &);
};
}}   // namespace GameScript::Internal
