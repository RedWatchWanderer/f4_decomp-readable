// The data of the Pip-Boy: PipboyValue and its kinds, a single value, an array and an object with named members.
// src: PDB 1.10.155 (bases, members, virtual functions and those methods that the source calls). The original has a header for
// each of them. Do not include it together with the older shared/PipboyValue.h and PipboyPrimitiveValue.h.
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTHashMap.h"
#include "BSTSet.h"

class BSBinarySerializer;
namespace Json { class Value; }

class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE : unsigned char
    {
        SDT_BOOL,
        SDT_INT_8,
        SDT_UINT_8,
        SDT_INT_32,
        SDT_UINT_32,
        SDT_FLOAT,
        SDT_STRING,
        SDT_ARRAY,
        SDT_OBJECT,
    };

    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const = 0;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    static unsigned int uiNextIdS;
    unsigned int uiId;              // 0x08
    bool IsDirtyToGame;             // 0x0c
    bool IsDirtyToCompanion;        // 0x0d
    PipboyValue* pParentValue;      // 0x10
};

template <class T> class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const;
    virtual void OnValueChanged();

    operator T() const { return Value; }

    T Value;                        // 0x18
};

class PipboyArray : public PipboyValue
{
public:
    virtual ~PipboyArray();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const;

    unsigned int GetSize() const;
    template <class T> const T* GetElement(unsigned int auiIndex) const { return static_cast<const T*>(Elements[auiIndex]); }

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;            // 0x18
    BSTSet<unsigned int> AddedElementsIds;                             // 0x30
    BSTArray<unsigned int, BSTArrayHeapAllocator> RemovedElementIds;   // 0x60
    bool bNewlyCreated;                                                // 0x78
};

class PipboyObject : public PipboyValue
{
public:
    virtual ~PipboyObject();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const;

    template <class T> const T* GetMember(const BSFixedString& arName) const;
    template <class T> const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const;

    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;                 // 0x18
    BSTSet<unsigned int> AddedMemberIds;                               // 0x48
    BSTArray<unsigned int, BSTArrayHeapAllocator> RemovedMemberIds;    // 0x78
    bool bNewlyCreated;                                                // 0x90
};

// The value with this name, or null
template <class T> const T* PipboyObject::GetMember(const BSFixedString& arName) const
{
    PipboyValue* pvalue = nullptr;
    MemberMap.GetAt(arName, pvalue);
    return static_cast<const T*>(pvalue);
}

template <class T> const PipboyPrimitiveValue<T>* PipboyObject::GetPrimitiveMember(const BSFixedString& arName) const
{
    PipboyValue* pvalue = nullptr;
    MemberMap.GetAt(arName, pvalue);
    return static_cast<const PipboyPrimitiveValue<T>*>(pvalue);
}
