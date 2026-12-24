// Functions of game/interface/UIUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x1412c1230
namespace ns_UIUtils_CreateManagedString {
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        char* GetBuffer() const { return buffer; }

    private:
        char* buffer;
    };
};

int GetUtf8SequenceLength(unsigned int codePoint);

namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** text);
void EncodeChar(char* buffer, __int64* offset, unsigned int codePoint);

inline unsigned long DecodeNextChar(const char** text)
{
    unsigned long codePoint = DecodeNextChar_Advance0(text);
    if (!codePoint)
        --*text;
    return codePoint;
}

inline unsigned long DecodeStringChar(const char*& cursor, int& firstByte)
{
    firstByte = cursor ? *cursor : 0;
    return DecodeNextChar(&cursor);
}
}

namespace GFx {
class Value;
class Movie {
public:
    void CreateString(Value* value, const char* text);
};
}
}

namespace UIUtils {
// src: PC_PDB_2019 0x1412c1230
void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* text)
{
    const size_t length = std::strlen(text);
    bool valid = true;
    const char* cursor = text;
    int encodedLength = 0;
    if (cursor) {
        int firstByte;
        unsigned long codePoint = Scaleform::UTF8Util::DecodeStringChar(cursor, firstByte);
        if (!codePoint && firstByte)
            goto transcode;
        while (valid && codePoint) {
            if (codePoint == 0xfffd)
                valid = false;
            codePoint = Scaleform::UTF8Util::DecodeStringChar(cursor, firstByte);
            if (!codePoint && firstByte)
                goto transcode;
        }
    }
    if (valid)
        goto copyUtf8;
transcode: {
        for (unsigned int i = 0; i < length; ++i) {
            encodedLength += GetUtf8SequenceLength(text[i] & 0xff);
        }
        MemoryManager::AutoScrapBuffer buffer(encodedLength + 1, 8);
        __int64 offset = 0;
        for (unsigned int i = 0; i < length; ++i)
            Scaleform::UTF8Util::EncodeChar(buffer.GetBuffer(), &offset, text[i] & 0xff);
        buffer.GetBuffer()[encodedLength] = '\0';
        movie.CreateString(value, buffer.GetBuffer());
    }
    return;

copyUtf8:
    movie.CreateString(value, text);
}
}
}   // namespace ns_UIUtils_CreateManagedString

// @f4 0x1412c13d0
namespace ns_UIUtils_SetText {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

namespace UIUtils {
// UIUtils::SetText  // src: modding community (Buffout 4 PDB)
void SetText(Scaleform::GFx::Value& object, const char* text, bool html, bool updateSize);

// Sets the text of a text field of a movie.
void SetText(Scaleform::GFx::Value& object, const char* text, bool html, bool updateSize)
{
    Scaleform::GFx::Value args[3] = { text, html, updateSize };
    object.Invoke("SetText", 0, args, 3);
}
}
}   // namespace ns_UIUtils_SetText

// @f4 0x1412c2580
namespace ns_lambda_c394edef_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;
class TESForm;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

// The inner lambda in UIUtils.cpp that checks one inventory item: what it captures, in order.
class lambda_e897b7032234fdf5e4fb1febde4e09fb
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return lambda_e897b703_operator_call(arItem); }
    BSContainer::ForEachResult lambda_e897b703_operator_call(const BGSInventoryItem& arItem) const;   // operator(), out of line

    const TESForm*& rpForm;
    bool& rbFound;
    unsigned int& ruiCount;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    lambda_e897b7032234fdf5e4fb1febde4e09fb& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_30b8e011(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// The lambda in UIUtils.cpp that searches one container reference: what it captures, in order.
class lambda_c394edef636492ad4e134fcda96816b5
{
public:
    BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& arspContainerRef) const;

    const TESForm*& rpForm;
    bool& rbFound;
    unsigned int& ruiCount;
};

// src: PC_PDB_2019 0x1412c2580
BSContainer::ForEachResult lambda_c394edef636492ad4e134fcda96816b5::operator()(const NiPointer<TESObjectREFR>& arspContainerRef) const
{
    if (arspContainerRef)
    {
        TESObjectREFR* pRef = arspContainerRef;
        lambda_e897b7032234fdf5e4fb1febde4e09fb func = { rpForm, rbFound, ruiCount };
        BGSInventoryList* pList = pRef->pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
            {
                if (func(*it) != BSContainer::Continue)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer(pRef);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
                TESContainer_ForEachContainerObject_lambda_30b8e011(pContainer, kVisitor);
            }
        }
    }
    return rbFound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_lambda_c394edef_operator_call

// @f4 0x1412c39b0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d5ef2ffd {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_b99633af(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_d5ef2ffd(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_b99633af(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d5ef2ffd

// @f4 0x1412c3a40
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_94c0b251 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_486639bd(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_94c0b251(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_486639bd(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_94c0b251

// @f4 0x1412c4ab0
namespace ns_RobotSelectionCallback_BuildBotList {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class ScrapHeap;
class BGSKeyword;
class TBO_InstanceData;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's heap string.  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
class Unknown_String {
public:
    explicit Unknown_String(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(apString, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set.  src: f4decomp_symbols.json 0x140044040
    bool BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* apString, size_t auiLength);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// The button texts: a BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol>>.
class Unknown_StringArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::Add<const char*>.
    // src: f4decomp_symbols.json 0x140b74ec0
    uint32_t BSTArray_Add_MainMenu_ModManager(const char* apString);

    void AddText(const char* apString)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown_String));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_String* slot = static_cast<Unknown_String*>(pBuffer) + index;
            if (slot) {
                new (slot) Unknown_String(apString);
            }
        }
    }
};

// The handle-counted part of a reference: the count is the low ten bits.  src: PC_PDB_2019 BSHandleRefObject
class Unknown_HandleObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// The keyword interface of a reference.  src: PC_PDB_2019 IKeywordFormBase
class Unknown_KeywordForm {
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};

// src: f4decomp_symbols.json (ExtraDataList::GetInstanceData)
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 TESObjectREFR, Actor (the members this function reads)
class Unknown_Form {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void Unk5b8();
    virtual void Unk5c0();
    virtual void Unk5c8();
    virtual void Unk5d0();
    virtual void Unk5d8();
    virtual void Unk5e0();
    virtual void Unk5e8();
    virtual void Unk5f0();
    virtual void Unk5f8();
    virtual bool Unk600(bool abArg);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Unknown_HandleObject handleObject;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
};

// The reference: the form part, then its keyword interface at 0x50.
class TESObjectREFR : public Unknown_Form, public Unknown_KeywordForm {
public:
    const char* GetDisplayFullName();

    bool HasKeywordWithInstance(const BGSKeyword* apKeyword)
    {
        const TBO_InstanceData* pData = extraList->GetInstanceData();
        return HasKeyword(apKeyword, pData);
    }

    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    ExtraDataList* extraList;
};

namespace ActorUtils {
// src: f4decomp_symbols.json
bool IsRobot(const TESObjectREFR& arRef);
}

// NiPointer<Actor>.
class Unknown_ActorPtr {
public:
    Unknown_ActorPtr() : m_pObject(nullptr) {}
    Unknown_ActorPtr(const Unknown_ActorPtr& arPtr) : m_pObject(arPtr.m_pObject)
    {
        TESObjectREFR* pObject = arPtr.m_pObject;
        if (pObject) {
            pObject->handleObject.IncRefCount();
        }
        m_pObject = pObject;
    }
    ~Unknown_ActorPtr()
    {
        if (m_pObject) {
            m_pObject->handleObject.DecRefCount();
        }
    }

    Unknown_ActorPtr& operator=(const Unknown_ActorPtr& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            TESObjectREFR* pOld = m_pObject;
            if (arPtr.m_pObject) {
                arPtr.m_pObject->handleObject.IncRefCount();
            }
            m_pObject = arPtr.m_pObject;
            if (pOld) {
                pOld->handleObject.DecRefCount();
            }
        }
        return *this;
    }

    TESObjectREFR* operator->() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

// BSPointerHandle<Actor>.
struct Unknown_Handle {
    uint32_t iHandle;
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer.  src: f4decomp_symbols.json 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const Unknown_Handle& arHandle, Unknown_ActorPtr& arPtr);

// The actor a handle refers to, if any.
inline Unknown_ActorPtr Unknown_GetActor(const Unknown_Handle& arHandle)
{
    Unknown_ActorPtr spActor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, spActor);
    return spActor;
}

// The game's process lists; the high actors' handles lie at 0x40.  src: PC_PDB_2019 (ProcessLists)
struct Unknown_ProcessLists {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Unknown_Handle* highActorHandles;
    uint32_t highActorCapacity;
    uint32_t highActorPad;
    uint32_t highActorCount;
};

extern Unknown_ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

// The keyword the bots to list must have.
extern BGSKeyword* ModdableBotKeyword_pForm;

// The base bot and cancel button texts.  src: f4decomp_symbols.json
extern SettingT<GameSettingCollection> sBaseBot;
extern SettingT<GameSettingCollection> sCancel;

// A BSTArray<NiPointer<Actor>>.
class Unknown_BotArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_ActorPtr& arBot)
    {
        Unknown_HeapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ActorPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_ActorPtr* slot = static_cast<Unknown_ActorPtr*>(data) + index;
            if (slot) {
                new (slot) Unknown_ActorPtr(arBot);
            }
        }
    }
};

namespace {
// src: PC_PDB_2019 `anonymous namespace'::RobotSelectionCallback
class RobotSelectionCallback {
public:
    virtual ~RobotSelectionCallback();

    void BuildBotList(Unknown_StringArray& ButtonA);

    uint64_t unk08;
    Unknown_BotArray Bots;
};
}

// Lists the robots among the high actors that carry the keyword, with a button for each, then the base bot and
// cancel buttons.
// src: PC_PDB_2019 0x1412c4ab0
void RobotSelectionCallback::BuildBotList(Unknown_StringArray& ButtonA)
{
    BGSKeyword* pKeyword = ModdableBotKeyword_pForm;
    Unknown_ActorPtr spActor;
    for (uint32_t i = 0; i < BSTSingletonSDMBase_pinstanceS_15->highActorCount; ++i) {
        spActor = Unknown_GetActor(BSTSingletonSDMBase_pinstanceS_15->highActorHandles[i]);
        if (spActor.m_pObject && !spActor->Unk600(false) && ActorUtils::IsRobot(*spActor.m_pObject) && pKeyword
            && spActor->HasKeywordWithInstance(pKeyword)) {
            Bots.Add(spActor);
            ButtonA.BSTArray_Add_MainMenu_ModManager(spActor->GetDisplayFullName());
        }
    }
    ButtonA.AddText(sBaseBot.uValue.str);
    ButtonA.AddText(sCancel.uValue.str);
}

}   // namespace ns_RobotSelectionCallback_BuildBotList
