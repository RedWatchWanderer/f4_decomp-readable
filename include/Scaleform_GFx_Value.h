// Scaleform_GFx_Value.h: Scaleform::GFx::Value (Scaleform GFx 4, class, 0x20): an ActionScript value in a movie
// Header wave, 10 Dec 2026 (requested by contributor #900310): written from the PC_PDB_2019 facts (credit: mathisto).
// The compiler's own layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset
// and the size, and ValueUnion is 8 bytes as in the PDB.
// ValueType's enumerators are the Scaleform SDK's (the 2019 PDB facts carry none); the ones the verified 0x1412bc7a0 uses
// are in its bytes: VT_Number 5, VT_String 6, VTC_ManagedBit 0x40, VTC_TypeMask 0x8f with VT_DisplayObject 10.
// Layout only. In the game Value's constructors, destructor and accessors are inline SDK code: write what they do the way
// the verified 0x1412bc7a0 does (a managed value, Type & VTC_ManagedBit, is released through
// pObjectInterface->ObjectRelease, Scaleform_GFx_Value_ObjectInterface_ObjectRelease). Movie is declared only: its bases (RefCountBase<Movie,327> and the
// polymorphic StateBag) are not shared yet.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
#pragma once
#include "f4_common.h"

namespace Scaleform
{
    namespace GFx
    {
        class Movie;
        class MovieImpl;

        class Value
        {
        public:
            class ObjectInterface;

            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Null = 0x01,
                VT_Boolean = 0x02,
                VT_Int = 0x03,
                VT_UInt = 0x04,
                VT_Number = 0x05,
                VT_String = 0x06,
                VT_StringW = 0x07,
                VT_Object = 0x08,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a,
                VT_Closure = 0x0b,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

#if defined(SCALEFORM_GFX_VALUE_SPECIAL_MEMBERS)
            // Opt-in: the value's own functions, inline as in the game, which pass everything on to the movie.
            // src: PDB 1.10.155 (names and signatures); the bodies of the destructor, ReleaseManagedValue and ChangeType are
            // those of the game's copies 0x140a01a60, 0x140a01cd0 and 0x140af7b70
            Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
            Value(unsigned long aValue) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.UIValue = aValue; }
            Value(double aValue) : pObjectInterface(nullptr), Type(VT_Number) { mValue.NValue = aValue; }
            ~Value();

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool GetMember(const char* apName, Value* apValue) const;
            bool SetMember(const char* apName, const Value& arValue);
            bool PushBack(const Value& arValue);
            bool RemoveElements(unsigned int auiIndex, int aiCount);
            bool ClearElements() { return RemoveElements(0, -1); }
            Movie* GetMovie() const;
            void ReleaseManagedValue();
            void ChangeType(ValueType aeType);
#endif

            ObjectInterface* pObjectInterface;   // 0x0
            ValueType Type;   // 0x8
            ValueUnion mValue;   // 0x10
            unsigned __int64 DataAux;   // 0x18
        };

#if defined(SCALEFORM_GFX_VALUE_SPECIAL_MEMBERS)
        // Only the functions that the source calls; the bases and members are left out, so no object of it can be made here.
        class Movie
        {
        public:
            void CreateObject(Value* apValue, const char* apClassName, const Value* apArgs, unsigned int auiArgs);   // 0x1420ff480
            void CreateArray(Value* apValue);   // 0x1420ff050

        private:
            Movie();
        };

        class Value::ObjectInterface
        {
        public:
            virtual ~ObjectInterface();

            void ObjectRelease(Value* apValue, void* apData);
            bool GetMember(void* apData, const char* apName, Value* apValue, bool abIsDisplayObject) const;
            bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDisplayObject);
            bool PushBack(void* apData, const Value& arValue);
            bool RemoveElements(void* apData, unsigned int auiIndex, int aiCount);

            MovieImpl* pMovieRoot;   // 0x8
        };

        inline void Value::ReleaseManagedValue()
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = nullptr;
        }
        inline void Value::ChangeType(ValueType aeType)
        {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = aeType;
        }
        inline Value::~Value() { ChangeType(VT_Undefined); }
        inline bool Value::GetMember(const char* apName, Value* apValue) const { return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject()); }
        inline bool Value::SetMember(const char* apName, const Value& arValue) { return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject()); }
        inline bool Value::PushBack(const Value& arValue) { return pObjectInterface->PushBack(mValue.pData, arValue); }
        inline bool Value::RemoveElements(unsigned int auiIndex, int aiCount) { return pObjectInterface->RemoveElements(mValue.pData, auiIndex, aiCount); }
        // MovieImpl begins with its base Movie; its class is not in the shared headers
        inline Movie* Value::GetMovie() const { return reinterpret_cast<Movie*>(pObjectInterface->pMovieRoot); }
#endif
    }
}
