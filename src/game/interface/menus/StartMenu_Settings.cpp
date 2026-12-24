// Functions of game/interface/menus/StartMenu_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140bc3700
#pragma push_macro("SF_INLINE")
namespace ns_StartMenuBase_SendAudioOptions {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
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
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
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

class TESForm;

// What a visitor returns.  src: PC_PDB_2019 (enum name BSContainer::ForEachResult); values src: reasoned
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A form type.  src: PC_PDB_2019 (enum name)
enum ENUM_FORM_ID {
};

// The game's loaded data.  src: PC_PDB_2019 (class name); layout src: reasoned (one array of forms per form type from
// +68)
class TESDataHandler {
public:
    // An array of form pointers.  src: reasoned (data, capacity, size; 0x18 bytes)
    struct FormArray {
        TESForm** data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
        uint32_t pad14;
        struct iterator {
            iterator(TESForm** item) : current(item) {}
            TESForm*& operator*() const { return *current; }
            iterator& operator++()
            {
                ++current;
                return *this;
            }
            bool operator!=(const iterator& other) const { return current != other.current; }
            TESForm** current;
        };
        iterator begin()
        {
            TESForm** item = 0;
            if (size) {
                item = data;
            }
            return iterator(item);
        }
        iterator end()
        {
            TESForm** item;
            if (!size) {
                item = 0;
            } else {
                item = data + size;
            }
            return iterator(item);
        }
    };

    // Calls the functor on each form of a type until it stops.  src: modding community (Buffout 4 PDB name
    // TESDataHandler::ForEachFormOfType); body src: reasoned (the game's out-of-line copy)
    template <class F>
    void ForEachFormOfType(ENUM_FORM_ID type, F& functor)
    {
        FormArray& forms = formArrays[type];
        for (FormArray::iterator it = forms.begin(), end = forms.end(); it != end; ++it) {
            if (*it && functor(*it) == BSContainer::kStop) {
                break;
            }
        }
    }

    uint8_t pad000[0x68];
    FormArray formArrays[1];   // +68
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// The audio system.  src: PC_PDB_2019 (class name); layout src: reasoned (the volume the audio settings show)
class BSAudioManager {
public:
    uint8_t pad000[0x210];
    float masterVolume;   // +210
};
// BSAudioManager::QPlatformInstance  // src: PC_PDB_2019 0x141ac9a70
BSAudioManager* BSAudioManager_QInstance();

// Audio conversions.  src: PC_PDB_2019 (namespace name)
namespace BSAudioUtil {
    // src: PC_PDB_2019 (bound name)
    float AudioVolumeToSlider(float volume);
}

namespace Scaleform {
namespace GFx {
    // A Scaleform movie.  src: PC_PDB_2019 (class name)
    class Movie;
}
}

// The start menu's settings helpers.  src: PC_PDB_2019 (namespace name)
namespace nsStartMenu_Settings {
    // Marks the settings of each form as shown in the movie.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (the movie and the options array)
    class MarkAsShownFunctor {
    public:
        MarkAsShownFunctor(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value& options) : movie(movie), options(&options) {}
        // src: PC_PDB_2019 (bound name)
        BSContainer::ForEachResult operator()(TESForm* form);
        Scaleform::GFx::Movie* movie;
        Scaleform::GFx::Value* options;
    };
}

// The menu the main menu and its submenus share.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: IMenu::uiMovie at +40)
class StartMenuBase {
public:
    uint8_t pad000[0x40];
    Scaleform::GFx::Movie* uiMovie;   // +40
protected:
    void SendAudioOptions(Scaleform::GFx::Value& arOptionArray);
};

// Fills the first audio option from the master volume, then marks the settings shown.  src: PC_PDB_2019 0x140bc3700
void StartMenuBase::SendAudioOptions(Scaleform::GFx::Value& arOptionArray)
{
    Scaleform::GFx::Value option;
    if (arOptionArray.GetElement(0, &option)) {
        float volume = BSAudioUtil::AudioVolumeToSlider(BSAudioManager_QInstance()->masterVolume);
        option.SetMember("ID", Scaleform::GFx::Value(27u));
        option.SetMember("value", Scaleform::GFx::Value(volume));
        option.SetMember("defaultVal", Scaleform::GFx::Value(1.0));
    }
    TESDataHandler* dataHandler = BSTSingletonSDMBase_pinstanceS_17;
    if (dataHandler) {
        nsStartMenu_Settings::MarkAsShownFunctor functor(uiMovie, arOptionArray);
        dataHandler->ForEachFormOfType(ENUM_FORM_ID(134), functor);
    }
}
}   // namespace ns_StartMenuBase_SendAudioOptions
#pragma pop_macro("SF_INLINE")

// @f4 0x140bc44b0
#pragma push_macro("SF_INLINE")
namespace ns_nsStartMenu_Settings_MarkAsShownFunctor_operator_call {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        bool PushBack(void* data, const Value& value);
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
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
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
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

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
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

// A Scaleform movie.  src: PC_PDB_2019 (class name)
namespace Scaleform {
namespace GFx {
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};
}  // namespace GFx
}  // namespace Scaleform

class TESFile;
class TESForm;
// A part of a form.  src: PC_PDB_2019 (class name); virtual functions src: modding community (CommonLibF4)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitializeDataComponent(TESFile* file);
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, TESForm* owner);
};

// A form.  src: PC_PDB_2019 (class name and layout)
class TESForm : public BaseFormComponent {
public:
    uint64_t SourceFiles;            // +08 (a TESFileContainer)
    unsigned int iFormFlags;         // +10
    unsigned int iFormID;            // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;         // +1A
    uint8_t pad1B[0x5];
};

// A form's name.  src: PC_PDB_2019 (class name); virtual functions src: modding community (CommonLibF4)
class TESFullName : public BaseFormComponent {
public:
    virtual const char* GetFullName() const;
    virtual unsigned int GetFullNameLength() const;
    uint8_t pad08[0x8];
};

// The audio side of a sound category.  src: PC_PDB_2019 (class name)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// A sound category, with its volume and whether the settings menu shows it.  src: PC_PDB_2019 (class name and bases);
// layout src: reasoned (the volume, the flags and the default menu volume the settings menu reads)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    // The category's flags.  src: reasoned (bit 1: shown in the settings menu)
    enum {
        kShouldAppearOnMenu = 1 << 1,
    };
    uint8_t pad38[0x10];
    float volumeMult;                 // +48
    uint8_t pad4C[0x14];
    unsigned int flags;               // +60
    uint8_t pad64[0x10];
    uint16_t defaultMenuValue;        // +74
};

// What a visitor returns.  src: PC_PDB_2019 (enum name BSContainer::ForEachResult); values src: reasoned
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// Audio conversions.  src: PC_PDB_2019 (namespace name)
namespace BSAudioUtil {
    // src: PC_PDB_2019 (bound name)
    float AudioVolumeToSlider(float volume);
}

// The start menu's settings helpers.  src: PC_PDB_2019 (namespace name)
namespace nsStartMenu_Settings {
    // Adds an entry for each sound category the settings menu shows.  src: PC_PDB_2019 (class name and layout)
    class MarkAsShownFunctor {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);
        Scaleform::GFx::Movie& rUIMovie;
        Scaleform::GFx::Value& rEntryList;
    };
}

// Adds a settings entry (name, id, volume and default volume) for a sound category that the menu shows.
// src: PC_PDB_2019 0x140bc44b0
BSContainer::ForEachResult nsStartMenu_Settings::MarkAsShownFunctor::operator()(TESForm* apForm)
{
    BGSSoundCategory* category = static_cast<BGSSoundCategory*>(apForm);
    bool shown = (category->flags & BGSSoundCategory::kShouldAppearOnMenu) != 0;
    if (shown) {
        Scaleform::GFx::Value entry;
        float volume = BSAudioUtil::AudioVolumeToSlider(category->volumeMult);
        float defaultVolume = BSAudioUtil::AudioVolumeToSlider((float)category->defaultMenuValue * (1.0f / 65535.0f));
        rUIMovie.CreateObject(&entry, 0, 0, 0);
        entry.SetMember("text", Scaleform::GFx::Value(category->GetFullName()));
        entry.SetMember("ID", Scaleform::GFx::Value(category->iFormID));
        entry.SetMember("value", Scaleform::GFx::Value(volume));
        entry.SetMember("defaultVal", Scaleform::GFx::Value(defaultVolume));
        rEntryList.PushBack(entry);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_nsStartMenu_Settings_MarkAsShownFunctor_operator_call
#pragma pop_macro("SF_INLINE")

// @f4 0x142a8b110
namespace ns_init_bInvertMovementThumbstick {
// src: PC_PDB_2019 0x142a8b110: bInvertMovementThumbstick. One definition, two functions: its dynamic initializer 0x142a8b110 and its atexit
// destructor 0x142bd04b0.
SettingT<INISettingCollection> bInvertMovementThumbstick("bInvertMovementThumbstick:Controls", false);
}   // namespace ns_init_bInvertMovementThumbstick

// @f4 0x142a8b170
namespace ns_init_bSaveOnPause {
// src: PC_PDB_2019 0x142a8b170: bSaveOnPause. One definition, two functions: its dynamic initializer 0x142a8b170 and its atexit
// destructor 0x142bd04f0.
SettingT<INIPrefSettingCollection> bSaveOnPause("bSaveOnPause", true);
}   // namespace ns_init_bSaveOnPause

// @f4 0x142a8b1d0
namespace ns_init_bSaveOnRest {
// src: PC_PDB_2019 0x142a8b1d0: bSaveOnRest. One definition, two functions: its dynamic initializer 0x142a8b1d0 and its atexit
// destructor 0x142bd0530.
SettingT<INIPrefSettingCollection> bSaveOnRest("bSaveOnRest", true);
}   // namespace ns_init_bSaveOnRest

// @f4 0x142a8b230
namespace ns_init_bSaveOnTravel {
// src: PC_PDB_2019 0x142a8b230: bSaveOnTravel. One definition, two functions: its dynamic initializer 0x142a8b230 and its atexit
// destructor 0x142bd0570.
SettingT<INIPrefSettingCollection> bSaveOnTravel("bSaveOnTravel", true);
}   // namespace ns_init_bSaveOnTravel

// @f4 0x142a8b290
namespace ns_init_bSaveOnWait {
// src: PC_PDB_2019 0x142a8b290: bSaveOnWait. One definition, two functions: its dynamic initializer 0x142a8b290 and its atexit
// destructor 0x142bd05b0.
SettingT<INIPrefSettingCollection> bSaveOnWait("bSaveOnWait", true);
}   // namespace ns_init_bSaveOnWait

// @f4 0x142a8b2f0
namespace ns_init_bShowFloatingQuestMarkers {
// src: PC_PDB_2019 0x142a8b2f0: bShowFloatingQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b2f0 and its atexit
// destructor 0x142bd05f0.
SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers("bShowFloatingQuestMarkers:GamePlay", true);
}   // namespace ns_init_bShowFloatingQuestMarkers

// @f4 0x142a8b350
namespace ns_init_bShowQuestMarkers {
// src: PC_PDB_2019 0x142a8b350: bShowQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b350 and its atexit
// destructor 0x142bd0630.
SettingT<INIPrefSettingCollection> bShowQuestMarkers("bShowQuestMarkers:GamePlay", true);
}   // namespace ns_init_bShowQuestMarkers

// @f4 0x142a8bb30
namespace ns_init_fSpecularLODFadeMin {
// src: PC_PDB_2019 0x142a8bb30: fSpecularLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8bb30 and its atexit
// destructor 0x142bd0a70.
SettingT<INISettingCollection> fSpecularLODFadeMin("fSpecularLODFadeMin:LOD", 0.0f);
}   // namespace ns_init_fSpecularLODFadeMin

// @f4 0x142bd04b0
namespace ns_atexit_bInvertMovementThumbstick {
// src: PC_PDB_2019 0x142a8b110: bInvertMovementThumbstick. One definition, two functions: its dynamic initializer 0x142a8b110 and its atexit
// destructor 0x142bd04b0.
SettingT<INISettingCollection> bInvertMovementThumbstick("bInvertMovementThumbstick:Controls", false);
}   // namespace ns_atexit_bInvertMovementThumbstick

// @f4 0x142bd04f0
namespace ns_atexit_bSaveOnPause {
// src: PC_PDB_2019 0x142a8b170: bSaveOnPause. One definition, two functions: its dynamic initializer 0x142a8b170 and its atexit
// destructor 0x142bd04f0.
SettingT<INIPrefSettingCollection> bSaveOnPause("bSaveOnPause", true);
}   // namespace ns_atexit_bSaveOnPause

// @f4 0x142bd0530
namespace ns_atexit_bSaveOnRest {
// src: PC_PDB_2019 0x142a8b1d0: bSaveOnRest. One definition, two functions: its dynamic initializer 0x142a8b1d0 and its atexit
// destructor 0x142bd0530.
SettingT<INIPrefSettingCollection> bSaveOnRest("bSaveOnRest", true);
}   // namespace ns_atexit_bSaveOnRest

// @f4 0x142bd0570
namespace ns_atexit_bSaveOnTravel {
// src: PC_PDB_2019 0x142a8b230: bSaveOnTravel. One definition, two functions: its dynamic initializer 0x142a8b230 and its atexit
// destructor 0x142bd0570.
SettingT<INIPrefSettingCollection> bSaveOnTravel("bSaveOnTravel", true);
}   // namespace ns_atexit_bSaveOnTravel

// @f4 0x142bd05b0
namespace ns_atexit_bSaveOnWait {
// src: PC_PDB_2019 0x142a8b290: bSaveOnWait. One definition, two functions: its dynamic initializer 0x142a8b290 and its atexit
// destructor 0x142bd05b0.
SettingT<INIPrefSettingCollection> bSaveOnWait("bSaveOnWait", true);
}   // namespace ns_atexit_bSaveOnWait

// @f4 0x142bd05f0
namespace ns_atexit_bShowFloatingQuestMarkers {
// src: PC_PDB_2019 0x142a8b2f0: bShowFloatingQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b2f0 and its atexit
// destructor 0x142bd05f0.
SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers("bShowFloatingQuestMarkers:GamePlay", true);
}   // namespace ns_atexit_bShowFloatingQuestMarkers

// @f4 0x142bd0630
namespace ns_atexit_bShowQuestMarkers {
// src: PC_PDB_2019 0x142a8b350: bShowQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b350 and its atexit
// destructor 0x142bd0630.
SettingT<INIPrefSettingCollection> bShowQuestMarkers("bShowQuestMarkers:GamePlay", true);
}   // namespace ns_atexit_bShowQuestMarkers

// @f4 0x142bd0670
namespace ns_atexit_fActorLODMax {
// src: PC_PDB_2019 0x142a8b3b0: fActorLODMax. One definition, two functions: its dynamic initializer 0x142a8b3b0 and its atexit
// destructor 0x142bd0670.
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);
}   // namespace ns_atexit_fActorLODMax

// @f4 0x142bd06b0
namespace ns_atexit_fActorLODMin {
// src: PC_PDB_2019 0x142a8b420: fActorLODMin. One definition, two functions: its dynamic initializer 0x142a8b420 and its atexit
// destructor 0x142bd06b0.
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 5.0f);
}   // namespace ns_atexit_fActorLODMin

// @f4 0x142bd06f0
namespace ns_atexit_fGamepadHeadingSensitivityMax {
// src: PC_PDB_2019 0x142a8b4b0: fGamepadHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b4b0 and its atexit
// destructor 0x142bd06f0.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMax("fGamepadHeadingSensitivityMax:Controls", 1.5556f);
}   // namespace ns_atexit_fGamepadHeadingSensitivityMax

// @f4 0x142bd0730
namespace ns_atexit_fGamepadHeadingSensitivityMin {
// src: PC_PDB_2019 0x142a8b520: fGamepadHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b520 and its atexit
// destructor 0x142bd0730.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMin("fGamepadHeadingSensitivityMin:Controls", 0.4445f);
}   // namespace ns_atexit_fGamepadHeadingSensitivityMin

// @f4 0x142bd07b0
namespace ns_atexit_fItemLODMax {
// src: PC_PDB_2019 0x142a8b600: fItemLODMax. One definition, two functions: its dynamic initializer 0x142a8b600 and its atexit
// destructor 0x142bd07b0.
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 10.0f);
}   // namespace ns_atexit_fItemLODMax

// @f4 0x142bd07f0
namespace ns_atexit_fItemLODMin {
// src: PC_PDB_2019 0x142a8b670: fItemLODMin. One definition, two functions: its dynamic initializer 0x142a8b670 and its atexit
// destructor 0x142bd07f0.
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.5f);
}   // namespace ns_atexit_fItemLODMin

// @f4 0x142bd0830
namespace ns_atexit_fLightLODFadeMax {
// src: PC_PDB_2019 0x142a8b6e0: fLightLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8b6e0 and its atexit
// destructor 0x142bd0830.
SettingT<INISettingCollection> fLightLODFadeMax("fLightLODFadeMax:LOD", 3000.0f);
}   // namespace ns_atexit_fLightLODFadeMax

// @f4 0x142bd0870
namespace ns_atexit_fLightLODFadeMin {
// src: PC_PDB_2019 0x142a8b750: fLightLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8b750 and its atexit
// destructor 0x142bd0870.
SettingT<INISettingCollection> fLightLODFadeMin("fLightLODFadeMin:LOD", 0.0f);
}   // namespace ns_atexit_fLightLODFadeMin

// @f4 0x142bd08b0
namespace ns_atexit_fMeshLODFadeScalarMax {
// src: PC_PDB_2019 0x142a8b7e0: fMeshLODFadeScalarMax. One definition, two functions: its dynamic initializer 0x142a8b7e0 and its atexit
// destructor 0x142bd08b0.
SettingT<INISettingCollection> fMeshLODFadeScalarMax("fMeshLODFadeScalarMax:LOD", 3.0f);
}   // namespace ns_atexit_fMeshLODFadeScalarMax

// @f4 0x142bd08f0
namespace ns_atexit_fMeshLODFadeScalarMin {
// src: PC_PDB_2019 0x142a8b850: fMeshLODFadeScalarMin. One definition, two functions: its dynamic initializer 0x142a8b850 and its atexit
// destructor 0x142bd08f0.
SettingT<INISettingCollection> fMeshLODFadeScalarMin("fMeshLODFadeScalarMin:LOD", 1.0f);
}   // namespace ns_atexit_fMeshLODFadeScalarMin

// @f4 0x142bd0930
namespace ns_atexit_fMouseHeadingSensitivityMax {
// src: PC_PDB_2019 0x142a8b8c0: fMouseHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b8c0 and its atexit
// destructor 0x142bd0930.
SettingT<INISettingCollection> fMouseHeadingSensitivityMax("fMouseHeadingSensitivityMax:Controls", 0.06f);
}   // namespace ns_atexit_fMouseHeadingSensitivityMax

// @f4 0x142bd0970
namespace ns_atexit_fMouseHeadingSensitivityMin {
// src: PC_PDB_2019 0x142a8b930: fMouseHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b930 and its atexit
// destructor 0x142bd0970.
SettingT<INISettingCollection> fMouseHeadingSensitivityMin("fMouseHeadingSensitivityMin:Controls", 0.01f);
}   // namespace ns_atexit_fMouseHeadingSensitivityMin

// @f4 0x142bd09b0
namespace ns_atexit_fObjectLODMax {
// src: PC_PDB_2019 0x142a8b9a0: fObjectLODMax. One definition, two functions: its dynamic initializer 0x142a8b9a0 and its atexit
// destructor 0x142bd09b0.
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 30.0f);
}   // namespace ns_atexit_fObjectLODMax

// @f4 0x142bd09f0
namespace ns_atexit_fObjectLODMin {
// src: PC_PDB_2019 0x142a8ba10: fObjectLODMin. One definition, two functions: its dynamic initializer 0x142a8ba10 and its atexit
// destructor 0x142bd09f0.
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 5.0f);
}   // namespace ns_atexit_fObjectLODMin

// @f4 0x142bd0a30
namespace ns_atexit_fSpecularLODFadeMax {
// src: PC_PDB_2019 0x142a8bac0: fSpecularLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8bac0 and its atexit
// destructor 0x142bd0a30.
SettingT<INISettingCollection> fSpecularLODFadeMax("fSpecularLODFadeMax:LOD", 0.2f);
}   // namespace ns_atexit_fSpecularLODFadeMax

// @f4 0x142bd0a70
namespace ns_atexit_fSpecularLODFadeMin {
// src: PC_PDB_2019 0x142a8bb30: fSpecularLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8bb30 and its atexit
// destructor 0x142bd0a70.
SettingT<INISettingCollection> fSpecularLODFadeMin("fSpecularLODFadeMin:LOD", 0.0f);
}   // namespace ns_atexit_fSpecularLODFadeMin
