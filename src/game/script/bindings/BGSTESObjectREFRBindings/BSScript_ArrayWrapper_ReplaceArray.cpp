// src: PC_PDB_2019 0x1414200b0
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "types/BGSLocationRefType.h"

class ScrapHeap;
class BGSLocation;
class TESObjectREFR;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuf, unsigned int* apState);
public:
    char mgrStorage[0x480];

    void Deallocate(void* apMem, bool abAligned);
    static MemoryManager& GetSingleton();
};

extern "C" {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
}

__forceinline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace BSScript {

class ObjectTypeInfo;
class IVirtualMachine;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kFloatArray = 14,
        kVarArray = 16
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(RawType aType, bool abIsArray)
    {
        TypeInfo base(aType);
        uData = base.uData;
        if (abIsArray)
            uData.eRawType = static_cast<RawType>(aType + 10);
    }
};

class Array;

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetFloat_Fast(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        value.raw = conv.u;
    }

    void FromArray(const BSTSmartPointer<Array>& aspArray);

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();

    static void operator delete(void* apPtr)
    {
        MemoryManager::GetSingleton().Deallocate(apPtr, false);
    }

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void CreateStruct();
    virtual bool CreateArray(const TypeInfo& arType, uint32_t auiSize, BSTSmartPointer<Array>& aspOutArray) = 0;
};

} // namespace BSScript

BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings(BGSLocation*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocationRefType(BGSLocationRefType*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);

namespace BSScript {

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<Variable> {
    static Variable CreateVarFromValue(Variable aVal, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable CreateVarFromValue(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat_Fast(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BGSLocation*> {
    static __forceinline Variable CreateVarFromValue(BGSLocation* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings(apVal, arVM); }
};

template <>
struct TypeTraits<BGSLocationRefType*> {
    static __forceinline Variable CreateVarFromValue(BGSLocationRefType* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_BGSLocationRefType(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static __forceinline Variable CreateVarFromValue(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <class T>
struct ArrayTypeHelper;

template <>
struct ArrayTypeHelper<Variable> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kVar, true);
    }
};

template <>
struct ArrayTypeHelper<float> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kFloat, true);
    }
};

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);

    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& arsNewArray, IVirtualMachine& arVM)
    {
        kArrayVar = Variable(QTypeInfo(arVM));
        uint32_t uiCount = arsNewArray.size;
        if (uiCount != 0) {
            BSTSmartPointer<Array> pnewArray;
            if (arVM.CreateArray(QTypeInfo(arVM), uiCount, pnewArray) && pnewArray.get()) {
                for (uint32_t uicurElement = 0; uicurElement < arsNewArray.size; ++uicurElement) {
                    pnewArray->ElementsA[uicurElement] = TypeTraits<T>::CreateVarFromValue(arsNewArray[uicurElement], arVM);
                }
                kArrayVar.FromArray(pnewArray);
            }
        }
    }
};

template void ArrayWrapper<BGSLocationRefType*>::ReplaceArray<BSTArrayHeapAllocator>(const BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>&, IVirtualMachine&);

} // namespace BSScript
