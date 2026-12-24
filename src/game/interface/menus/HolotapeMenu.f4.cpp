// Functions of game/interface/menus/HolotapeMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140b81e90
namespace ns_HolotapeDataManager_SetHolotapeData {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// One saved holotape value.
struct HolotapeSaveData {
    BSFixedString key;
    BSFixedString value;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<HolotapeSaveData> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    HolotapeSaveData* Data() const { return static_cast<HolotapeSaveData*>(data); }

    void Add(const HolotapeSaveData& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HolotapeSaveData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) HolotapeSaveData(item);
        }
    }
};

// The singleton bases of the manager.  src: RTTI (BSTSingletonSDM, BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
struct BSTSDMTraits {
};

template <class Traits>
struct BSTSingletonSDMBase {
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > > {
    uint8_t unk00;
};

// Keeps the values the holotape programs saved.  src: PC_PDB_2019 0x140b81e90 (class layout)
class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~HolotapeDataManager();

    void SetHolotapeData(const BSFixedString& astrKey, BSFixedString& val);

    Unknown_Array HolotapesDataA;
};

// Sets the value saved under astrKey, adding it when the key is new.  src: PC_PDB_2019 0x140b81e90
void HolotapeDataManager::SetHolotapeData(const BSFixedString& astrKey, BSFixedString& val)
{
    bool found = false;
    for (uint32_t index = 0; index < HolotapesDataA.size; ++index) {
        if (HolotapesDataA.Data()[index].key == astrKey) {
            HolotapesDataA.Data()[index].value = val;
            found = true;
            break;
        }
    }
    if (!found) {
        HolotapeSaveData saveData;
        saveData.key = astrKey;
        saveData.value = val;
        HolotapesDataA.Add(saveData);
    }
}
}   // namespace ns_HolotapeDataManager_SetHolotapeData

// @f4 0x140b82070
namespace ns_HolotapeDataManager_LoadGame {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// The buffer a saved game is read from.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
class BGSLoadGameBuffer {
public:
    virtual void Unk00();
    // The version of the saved game.
    virtual uint8_t Unk08();

    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
    // Reads a string.  src: PC_PDB_2019 0x140d06d40 (BGSLoadGameBuffer::LoadString)
    void LoadStringA(BSFixedString& arFixedString);
};

// One saved holotape value.
struct HolotapeSaveData {
    BSFixedString key;
    BSFixedString value;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<HolotapeSaveData> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    HolotapeSaveData* Data() const { return static_cast<HolotapeSaveData*>(data); }

    void Add(const HolotapeSaveData& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HolotapeSaveData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) HolotapeSaveData(item);
        }
    }
};

// The singleton bases of the manager.  src: RTTI (BSTSingletonSDM, BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
struct BSTSDMTraits {
};

template <class Traits>
struct BSTSingletonSDMBase {
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > > {
    uint8_t unk00;
};

// Keeps the values the holotape programs saved.  src: PC_PDB_2019 0x140b82070 (class layout)
class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~HolotapeDataManager();

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_Array HolotapesDataA;
};

// Reads the saved holotape values (saves of version 0x35 and later): each value replaces the one with the same key
// or is added.  src: PC_PDB_2019 0x140b82070
void HolotapeDataManager::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->Unk08() >= 0x35) {
        uint32_t numSaveData = 0;
        apLoadGameBuffer->LoadDataEndian(&numSaveData, 4, 4);
        BSFixedString arSaveDataKey;
        BSFixedString arSaveDataValue;
        for (uint32_t i = 0; i < numSaveData; ++i) {
            apLoadGameBuffer->LoadStringA(arSaveDataKey);
            apLoadGameBuffer->LoadStringA(arSaveDataValue);
            bool found = false;
            for (uint32_t index = 0; index < HolotapesDataA.size; ++index) {
                if (HolotapesDataA.Data()[index].key == arSaveDataKey) {
                    HolotapesDataA.Data()[index].value = arSaveDataValue;
                    found = true;
                    break;
                }
            }
            if (!found) {
                HolotapeSaveData saveData;
                saveData.key = arSaveDataKey;
                saveData.value = arSaveDataValue;
                HolotapesDataA.Add(saveData);
            }
        }
    }
}
}   // namespace ns_HolotapeDataManager_LoadGame

// @f4 0x140b822a0
#pragma push_macro("SF_INLINE")
namespace ns_HolotapeMenu_ctor {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};


// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_52;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void SetMenuCanBeVisible(bool canBeVisible);

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};


// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    Allocator allocator;
    BSTArrayBase base;
};

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
class MenuOpenCloseEvent;
// The menu system.  src: PC_PDB_2019 (class name); layout src: reasoned (the menu open/close source at +18)
class UI {
public:
    uint8_t pad00[0x18];
    BSTEventSource<MenuOpenCloseEvent> menuOpenCloseEventSource;   // +18
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* BSTSingletonSDMBase_pinstanceS_26;
// The mouse cursor of the menus.  src: PC_PDB_2019 (class name)
class MenuCursor {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterCursor();
};
// The menu cursor singleton.  src: PC_PDB_2019 (MenuCursor* pinstanceS)
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_254;
// The holotape menu's name.  src: reasoned
extern BSFixedString HolotapeMenu_strHolotapePath;

// A playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// The menu that plays a holotape program.  src: PC_PDB_2019 (class name, bases and field names)
class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    HolotapeMenu(const UIMessage& arMessage);
    virtual ~HolotapeMenu();

    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> RegisteredSoundsA;   // +E8
    bool bUseOwnCursor;                                 // +100
    bool bIsMinigame;                                   // +101
};

// Builds the holotape menu: loads the movie, starts the program and reads whether it has its own cursor and is a
// mini game; registers the cursor and the menu open/close event.
// src: PC_PDB_2019 0x140b822a0
HolotapeMenu::HolotapeMenu(const UIMessage&)
{
    MemoryContextScope context(66);
    uiMenuFlags |= 0x8208009;
    ucDepthPriority = 9;
    const char* name = HolotapeMenu_strHolotapePath.QString();
    if (BSTSingletonSDMBase_pinstanceS_52->LoadMovie(*this, pUIMovie, name, "root1", Scaleform::GFx::Movie::kShowAll, 0.0f)) {
        MenuObj.Invoke("InitProgram", 0, 0, 0);
        Scaleform::GFx::Value useOwnCursor;
        bUseOwnCursor = MenuObj.GetMember("UseOwnCursor", &useOwnCursor) && useOwnCursor.GetBool();
        Scaleform::GFx::Value isMinigame;
        bIsMinigame = MenuObj.GetMember("IsMiniGame", &isMinigame) && isMinigame.GetBool();
    }
    if (bUseOwnCursor) {
        BSTSingletonSDMBase_pinstanceS_254->RegisterCursor();
    }
    BSTSingletonSDMBase_pinstanceS_26->menuOpenCloseEventSource.RegisterSink(this);
}
}   // namespace ns_HolotapeMenu_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140b832b0
namespace ns_HolotapeMenu_HandleEvent {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : pObjectInterface(nullptr), Type(VT_Number) { mValue.number = number; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count) {
        return pObjectInterface->Invoke(mValue.object, result, name, args, count, IsDisplayObject());
    }

private:
    enum ValueType {
        VT_Undefined = 0,
        VT_Number = 5,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 1 << 6,
        VTC_TypeMask = 0x8f,
    };
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
        bool Invoke(void* object, Value* result, const char* name, const Value* args, uint64_t count, bool displayObject);
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    virtual ~FunctionHandler();

private:
    unsigned int refCount;
};
}
}

class InputEvent {
public:
    virtual ~InputEvent();
    void SetHandled() const { handled = kHandled; }

private:
    enum HandleState { kUnhandled, kContinueProcessing, kHandled };
    unsigned int eventType;
    unsigned int device;
    InputEvent* next;
    unsigned char dispatchData[12];
    mutable HandleState handled;
};

class ThumbstickEvent : public InputEvent {
public:
    enum THUMBSTICK_ID { kLeft = 0xb, kRight = 0xc };

private:
    const char* userEvent;

public:
    THUMBSTICK_ID thumbstick;
    bool directionAvailable;
    float x;
    float y;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void HandleEvent(const ThumbstickEvent* event);

private:
    bool inputEventHandlingEnabled;
};

class IMenu : public Scaleform::GFx::FunctionHandler, public BSInputEventUser {
protected:
    Scaleform::GFx::Value menuObj;
};

class HolotapeMenu : public IMenu {
public:
    void HandleEvent(const ThumbstickEvent* event) override;
};

extern float appTimer_fRealTimeDelta;

// src: PC_PDB_2019 0x140b832b0
void HolotapeMenu::HandleEvent(const ThumbstickEvent* event) {
    Scaleform::GFx::Value args[] = {event->x, -event->y, appTimer_fRealTimeDelta};
    menuObj.Invoke(event->thumbstick == ThumbstickEvent::kLeft ? "OnLeftStickInput" : "OnRightStickInput", nullptr,
                   args, 3);
    event->SetHandled();
}
}   // namespace ns_HolotapeMenu_HandleEvent

// @f4 0x140b83410
namespace ns_HolotapeMenu_ProcessEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// A pooled string: equal strings share one entry.  src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;
};

// Sent when a menu opens or closes.  src: PC_PDB_2019 (MenuOpenCloseEvent)
class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

namespace InterfaceStrings {
const BSFixedString& QPauseMenu();
}

namespace Scaleform {
namespace GFx {
class Movie;

// The base of the Flash callback handlers.  src: PC_PDB_2019 Scaleform::GFx::FunctionHandler
class FunctionHandler {
public:
    virtual ~FunctionHandler();

    void* pRefCountImpl;
};

// A user-interface value.  src: PC_PDB_2019 Scaleform::GFx::Value; f4decomp_symbols.json (ObjectInterface members)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    enum ValueType {
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    };
    uint64_t DataAux;
};
}
}

class BSGFxShaderFXTarget;
class ButtonHintBar;
struct UIShaderFXInfo;

// A BSTArray of pointers on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: PC_PDB_2019 SWFToCodeFunctionHandler
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
};

// The input handler part of a menu.  src: PC_PDB_2019 BSInputEventUser (layout)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

    bool InputEventHandlingEnabled;
};

// The base of every menu.  src: PC_PDB_2019 IMenu (layout)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock (layout)
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown_HUDMode {
    double AlignedBuffer;
    bool hasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    Unknown_PointerArray ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    Unknown_PointerArray CachedColorFXInfosA;
    Unknown_PointerArray CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown_HUDMode MenuHUDMode;
};

// The holotape menu.  src: PC_PDB_2019 HolotapeMenu (layout)
class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*);

    Unknown_PointerArray RegisteredSoundsA;
    bool bUseOwnCursor;
    bool bIsMinigame;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(HolotapeMenu) == 264, "HolotapeMenu");

// Pauses or resumes a holotape minigame while the pause menu opens or closes.
// src: PC_PDB_2019 0x140b83410
BSEventNotifyControl HolotapeMenu::ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*)
{
    if (bIsMinigame && arEvent.MenuName == InterfaceStrings::QPauseMenu()) {
        Scaleform::GFx::Value pauseArg(arEvent.bOpening);
        MenuObj.Invoke("Pause", nullptr, &pauseArg, 1);
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_HolotapeMenu_ProcessEvent

// @f4 0x140b83550
namespace ns_HolotapeMenu_GetTextReplaceForm {
class TESForm;

class BSFixedString
{
public:
    explicit BSFixedString(const char* text);
    ~BSFixedString();

    void* pData;
};

class ExtraTextDisplayData
{
public:
    const TESForm* GetTextPairValue(const BSFixedString& key) const;
};

class ExtraDataList
{
public:
    ExtraTextDisplayData* GetTextData() const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }
    T* ptr;
};

class TESObjectREFR
{
public:
    char pad00[0x100];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// Active terminal reference, retained until the terminal menu closes.
extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;

class HolotapeMenu
{
protected:
    const TESForm* GetTextReplaceForm(const char* apStringKey);
};

// src: PC_PDB_2019 0x140b83550
const TESForm* HolotapeMenu::GetTextReplaceForm(const char* apStringKey)
{
    ExtraTextDisplayData* textData = TerminalMenuUtils_spTerminalRef ? TerminalMenuUtils_spTerminalRef->spExtraList->GetTextData() : nullptr;
    // Q14: Keep the result across the destruction of strKey.
    const TESForm* form = nullptr;
    if (textData) {
        BSFixedString strKey(apStringKey);
        form = textData->GetTextPairValue(strKey);
    }
    return form;
}
}   // namespace ns_HolotapeMenu_GetTextReplaceForm

// @f4 0x140b83650
namespace ns_HolotapeMenu_GetTextReplaceValue {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pData;
};

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* pval, void* pdata);
    };

    enum ValueType : uint32_t
    {
        VT_Number = 5,
        VT_String = 6
    };

    union ValueUnion
    {
        double NValue;
        const char* pString;
        void* pData;
    };

    void SetNumber(float val)
    {
        if ((static_cast<uint8_t>(Type >> 6) & 1) != 0)
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = nullptr;
        }
        Type = VT_Number;
        mValue.NValue = val;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

class TESForm
{
public:
    virtual void VFunc00() const;
    virtual void VFunc01() const;
    virtual void VFunc02() const;
    virtual void VFunc03() const;
    virtual void VFunc04() const;
    virtual void VFunc05() const;
    virtual void VFunc06() const;
    virtual void VFunc07() const;
    virtual void VFunc08() const;
    virtual void VFunc09() const;
    virtual void VFunc10() const;
    virtual void VFunc11() const;
    virtual void VFunc12() const;
    virtual void VFunc13() const;
    virtual void VFunc14() const;
    virtual void VFunc15() const;
    virtual void VFunc16() const;
    virtual void VFunc17() const;
    virtual void VFunc18() const;
    virtual void VFunc19() const;
    virtual void VFunc20() const;
    virtual void VFunc21() const;
    virtual void VFunc22() const;
    virtual void VFunc23() const;
    virtual void VFunc24() const;
    virtual void VFunc25() const;
    virtual void VFunc26() const;
    virtual void VFunc27() const;
    virtual void VFunc28() const;
    virtual void VFunc29() const;
    virtual void VFunc30() const;
    virtual void VFunc31() const;
    virtual void VFunc32() const;
    virtual void VFunc33() const;
    virtual void VFunc34() const;
    virtual void VFunc35() const;
    virtual void VFunc36() const;
    virtual void VFunc37() const;
    virtual void VFunc38() const;
    virtual void VFunc39() const;
    virtual void VFunc40() const;
    virtual void VFunc41() const;
    virtual void VFunc42() const;
    virtual void VFunc43() const;
    virtual void VFunc44() const;
    virtual void VFunc45() const;
    virtual void VFunc46() const;
    virtual void VFunc47() const;
    virtual void VFunc48() const;
    virtual void VFunc49() const;
    virtual void VFunc50() const;
    virtual void VFunc51() const;
    virtual void VFunc52() const;
    virtual const char* GetTextReplaceString(const BSFixedString& arKey) const;

    uint8_t aPad08[0x12];
    uint8_t cFormType;
    uint8_t aPad1B[0x15];
};

class TESGlobal : public TESForm
{
public:
    float fValue;
};

class HolotapeMenu
{
protected:
    const TESForm* GetTextReplaceForm(const char* apStringKey);
    void GetTextReplaceValue(const char* apStringKey, Scaleform::GFx::Value* apReturnVal);
};

static inline void AssignValueString(Scaleform::GFx::Value* apVal, const char* apText)
{
    if ((static_cast<uint8_t>(apVal->Type >> 6) & 1) != 0)
    {
        apVal->pObjectInterface->ObjectRelease(apVal, apVal->mValue.pData);
        apVal->pObjectInterface = nullptr;
    }
    apVal->Type = Scaleform::GFx::Value::VT_String;
    apVal->mValue.pString = apText;
}

// src: PC_PDB_2019 0x140b83650
void HolotapeMenu::GetTextReplaceValue(const char* apStringKey, Scaleform::GFx::Value* apReturnVal)
{
    const TESForm* pForm = GetTextReplaceForm(apStringKey);
    if (pForm)
    {
        if (pForm->cFormType == 0x0B)
        {
            apReturnVal->SetNumber(static_cast<const TESGlobal*>(pForm)->fValue);
        }
        else
        {
            AssignValueString(apReturnVal, pForm->GetTextReplaceString(BSFixedString(apStringKey)));
        }
    }
}
}   // namespace ns_HolotapeMenu_GetTextReplaceValue

// @f4 0x140b83dd0
namespace ns_BSTArray_ConstructItems_u_int_u_int_HolotapeSaveData {
// BSTArray_ConstructItems_u_int_u_int_HolotapeSaveData: fills a run of slots of an array of string pairs with copies of one pair, building each copy in
// place. BSFixedString's copy constructor is bound by name; the pair and the array are private stand-ins in own
// words.

class BSFixedString  // src: symbol map
{
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

struct StringPair
{
    BSFixedString first;
    BSFixedString second;
};

struct StringPairArray
{
    void BSTArray_ConstructItems_u_int_u_int_HolotapeSaveData(uint32_t start, uint32_t count, const StringPair& value);

    StringPair* entries;
};

void StringPairArray::BSTArray_ConstructItems_u_int_u_int_HolotapeSaveData(uint32_t start, uint32_t count, const StringPair& value)
{
    StringPair* slot = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        new (&slot[i]) StringPair(value);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_HolotapeSaveData

// @f4 0x140b84050
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_ea6bc415 {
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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_34c92a66(Manager* manager, Pair* pair);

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
void TESObjectREFR_ForEachInventoryItem_lambda_ea6bc415(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_34c92a66(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_ea6bc415

// @f4 0x140b84960
namespace ns_TMenuFactory_CreateMenu_HolotapeMenu {
extern __declspec(thread) uint32_t etMemContextS_2;

struct Allocator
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
    virtual void* Allocate(int size, int align) throw();
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern uint8_t TerminalHolotapeMenu_vftable[];
extern uint8_t TerminalHolotapeMenu_vftable_2[];
extern uint8_t TerminalHolotapeMenu_vftable_3[];

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x28];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x97];
    void* me0;
};

extern "C" void HolotapeMenu_ctor(Object2*, void*) throw();
extern "C" void* InterfaceStrings_QTerminalMenu() throw();
extern "C" void BSFixedString_operator_assign_BSFixedString(void*, void*) throw();
extern "C" void TESAudio_ActivateCategoryDucking(int) throw();
extern "C" void TerminalMenuUtils_PlayHolotapeMovie(void*) throw();

struct TLSGuard
{
    uint32_t old;
    TLSGuard(uint32_t v) throw() { old = etMemContextS_2; etMemContextS_2 = v; }
    ~TLSGuard() throw() { etMemContextS_2 = old; }
};

Object2* TMenuFactory_CreateMenu_HolotapeMenu(void* apArg1)
{
    TLSGuard guard(0x42);
    Object2* result = (Object2*)Scaleform_Memory_pGlobalHeap->Allocate(0x108, 0);
    if (result != 0)
    {
        HolotapeMenu_ctor(result, apArg1);
        result->m0 = TerminalHolotapeMenu_vftable;
        result->m10 = TerminalHolotapeMenu_vftable_2;
        result->me0 = TerminalHolotapeMenu_vftable_3;
        void* result3 = InterfaceStrings_QTerminalMenu();
        BSFixedString_operator_assign_BSFixedString(&result->m48, result3);
        TESAudio_ActivateCategoryDucking(0);
        TerminalMenuUtils_PlayHolotapeMovie(result->m40);
    }
    return result;
}
}   // namespace ns_TMenuFactory_CreateMenu_HolotapeMenu

// @f4 0x140b84a20
namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_DestructItems {
struct BSFixedString { ~BSFixedString(); void* data; };
struct StringPair { BSFixedString key; BSFixedString value; };
struct StringPairArray { StringPair* data; void DestroyRange(uint32_t index, uint32_t count); };
void StringPairArray::DestroyRange(uint32_t index, uint32_t count) { StringPair* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~StringPair(); }
}   // namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_DestructItems

// @f4 0x140b84b20
namespace ns_TerminalHolotapeMenu_ProcessChatterImpl {
namespace Scaleform {
namespace GFx {

class ObjectInterface;

class Value
{
public:
    enum { VT_Number = 5 };

    bool IsNumber() const { return (type & 0x8f) == VT_Number; }
    bool IsManaged() const { return (type >> 6) & 1; }
    const char* GetString() const
    {
        return IsManaged() ? *(const char**)data.object : (const char*)data.object;
    }
    double GetNumber() const { return data.number; }

    ObjectInterface* pObjectInterface;
    unsigned int type;
    union
    {
        void* object;
        double number;
    } data;
    void* pad18;
};

class Movie;

class FunctionHandler
{
public:
    struct Params
    {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}
}

enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_TERMINAL = 12 };

class BSFixedString
{
public:
    BSFixedString(const char* str);
    ~BSFixedString();
    const char* data;
};

namespace InterfaceStrings
{
const BSFixedString& QTerminalMenu();
}

class BSUIMessageData
{
public:
    static void SendUIStringMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type, const BSFixedString& str);
    static void SendUIStringFloatMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type, const BSFixedString& str, float value);
};

class HolotapeMenu
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& arParams) const;
};

class TerminalHolotapeMenu : public HolotapeMenu
{
public:
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& arParams) const;
    char pad[0x108 - 8];
};

// src: PC_PDB_2019 0x140b84b20
void TerminalHolotapeMenu::ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& arParams) const
{
    if (arParams.ArgCount == 1)
    {
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_TYPE_TERMINAL, BSFixedString(arParams.pArgs[0].GetString()));
    }
    else if (arParams.ArgCount == 2 && arParams.pArgs[1].IsNumber())
    {
        const char* name = arParams.pArgs[0].GetString();
        float value = (float)arParams.pArgs[1].GetNumber();
        BSUIMessageData::SendUIStringFloatMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_TYPE_TERMINAL, BSFixedString(name), value);
    }
}
}   // namespace ns_TerminalHolotapeMenu_ProcessChatterImpl
