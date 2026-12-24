// Functions of game/interface/menus/StartMenu_InputMapping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x140bbf8e0
namespace ns_StartMenuBase_SaveControls {
// Saves the remapped controls from the start menu's settings page and tells the menu movie about it.

// src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 0x141b27e60
    void SaveRemappings();
};

// src: PC_PDB_2019 (class name)
class UI {
public:
    // src: PC_PDB_2019 0x142043f00
    void UpdateControllerType();
};

extern ControlMap* BSTSingletonSDMBase_pinstanceS_84;
extern UI* BSTSingletonSDMBase_pinstanceS_26;

// Sent when the control mappings change.  src: PC_PDB_2019 (class name)
class ControlsRemappedEvent {
public:
    explicit ControlsRemappedEvent(bool remapped) : unk00(remapped), unk01(remapped) {}

    bool unk00;
    bool unk01;
};

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 0x140bc08f0
    void Notify(const Event& event);
};

// Owner of the global event sources.  src: PC_PDB_2019 (class name)
class BSTGlobalEvent {
public:
    // Tells the global event sources to shut down.  src: PC_PDB_2019 (class name)
    class KillSDMEventSource {
    public:
        uint64_t unk00;
    };

    // A global event source.  src: PC_PDB_2019 (class name)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 0x140a8c400
        EventSource(KillSDMEventSource* killSource);

        void* unk00;
        void* unk08;
        BSTEventSource<Event> source;
    };

    uint64_t unk00;
    uint64_t unk08;
    KillSDMEventSource killSDMEventSource;
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
extern BSTGlobalEvent::EventSource<ControlsRemappedEvent>* BSTSingletonSDMBase_pinstanceS_219;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_118[];

namespace Scaleform {
namespace GFx {
    // src: Scaleform GFx SDK (class name)
    class Value {
    public:
        // src: Scaleform GFx SDK (class name)
        class ObjectInterface {
        public:
            // src: PC_PDB_2019 0x1420b1d20
            bool Invoke(void* data, Value* result, const char* name, const Value* args, size_t numArgs, bool isDisplayObject);
        };

        bool Invoke(const char* name, Value* result = 0)
        {
            return objectInterface->Invoke(data, result, name, 0, 0, (type & 0x8F) == 0x0A);
        }

        ObjectInterface* objectInterface;
        uint32_t type;
        void* data;
        uint64_t unk18;
    };
}
}

// src: PC_PDB_2019 (class name)
class StartMenuBase {
protected:
    void SaveControls();

public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    // The menu's movie clip object.  src: reasoned name
    Scaleform::GFx::Value menuObj;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint8_t unk220;
    bool unk221;
};

// src: PC_PDB_2019 0x140bbf8e0
void StartMenuBase::SaveControls()
{
    BSTSingletonSDMBase_pinstanceS_84->SaveRemappings();
    BSTSingletonSDMBase_pinstanceS_26->UpdateControllerType();
    ControlsRemappedEvent event(true);
    if (!BSTSingletonSDMBase_pinstanceS_219) {
        BSTSingletonSDMBase_pinstanceS_219 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_118) BSTGlobalEvent::EventSource<ControlsRemappedEvent>(&BSTSingletonSDMBase_pinstanceS_8->killSDMEventSource);
    }
    BSTSingletonSDMBase_pinstanceS_219->source.Notify(event);
    menuObj.Invoke("onSettingsSaved");
    unk221 = false;
}
}   // namespace ns_StartMenuBase_SaveControls

// @f4 0x140bc0350
namespace ns_nsStartMenu_InputMapping_RemapHandler_dtor {
namespace Scaleform {

typedef size_t UPInt;

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

namespace GFx {

class Movie
{
public:
    void Release();
};

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VTC_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* val, void* pobj);
    };

    union ValueUnion
    {
        double NValue;
        void* pData;
    };

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    UPInt DataAux;
};

}
}

class BSInputEventReceiver
{
public:
    unsigned int uiCurrentInputTime;
    void* pUser;
};

namespace nsStartMenu_InputMapping {

class RemapHandler : public BSInputEventReceiver
{
public:
    ~RemapHandler();

    Scaleform::Ptr<Scaleform::GFx::Movie> spMoviePtr;
    const char* strRemapEventName;
    Scaleform::GFx::Value EntryList;
    Scaleform::GFx::Value MenuObj;
};

// src: PC_PDB_2019 0x140bc0350
RemapHandler::~RemapHandler()
{
}

}
}   // namespace ns_nsStartMenu_InputMapping_RemapHandler_dtor

// @f4 0x140bc0480
#pragma push_macro("SF_INLINE")
namespace ns_nsStartMenu_InputMapping_InputMappingCollector_operator_call {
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
        VT_Int = 3,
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
    void SetUndefined()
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

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform


// The game's helpers for Scaleform values.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* string);
}

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    const char* QString() const;
    void* pData;
};

// The engine's shared string that keeps the case.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedStringCS();
    ~BSFixedStringCS();
    unsigned int QLength() const;
    const char* QString() const;
    void* pData;
};

// The hash table templates.  src: PC_PDB_2019 (template names from the decorated names)
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key> struct BSTSetKeyValuePolicy;
template <class Key, class T, template <class> class KeyValuePolicy> struct BSTScatterTableEntry;

template <class Key, class T, template <class> class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef T mapped_type;
};

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits {
    typedef Key key_type;
};

// The hash table itself.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 BSTScatterTable)
template <class Traits>
class BSTScatterTableBase {
protected:
    // src: PC_PDB_2019 (bound name)
    bool SetAtIfNotPresentImpl(const typename Traits::key_type& key, const typename Traits::mapped_type& value);

    uint64_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    uint32_t pad14;
    void* sentinel;
    uint64_t allocatorPad;
    void* entries;
};

// The lookups of a set.  src: PC_PDB_2019 (class name); layout src: reasoned (the set's table starts 8 bytes in, after
// this base's virtual table)
template <class Traits>
class BSTSetBase {
public:
    virtual ~BSTSetBase();
    // src: PC_PDB_2019 (bound name)
    bool GetIsElement(const typename Traits::key_type& key) const;
};

// A hash set.  src: PC_PDB_2019 (class name)
template <class Key>
class BSTSet
    : public BSTSetBase<BSTSetTraits<Key, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >,
      public BSTScatterTableBase<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> > {
public:
    bool Insert(const Key& key) { return this->SetAtIfNotPresentImpl(key, key); }
};

// A kind of input device.  src: PC_PDB_2019 (enum name)
enum INPUT_DEVICE {
};

// The input devices.  src: PC_PDB_2019 (class name)
class BSInputDeviceManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetButtonNameFromID(INPUT_DEVICE device, int buttonID, BSFixedStringCS& name) const;
};
// The input device manager singleton.  src: reasoned
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_116;

// The controls list of the start menu's settings.  src: PC_PDB_2019 (namespace name)
namespace nsStartMenu_InputMapping {
    // The events already listed.  src: reasoned
    extern BSTSet<BSFixedString> nsStartMenu_InputMapping_CurrentMappingsA;

    // Adds one mapped control to the list the movie shows.  src: PC_PDB_2019 (struct name); layout src: reasoned (the
    // uses below)
    struct InputMappingCollector {
        void operator()(const BSFixedString& arMappingName, int aiInputKey, unsigned int uiSortIndex);

        Scaleform::GFx::Movie& rMovie;
        INPUT_DEVICE eDevice;
        Scaleform::GFx::Value& rEntryList;
        bool bUsePCKey;
    };
}

// Adds one control to the movie's list: the event's name, the button's name and its id, and its place in the list.
// Each event is listed only once, and a button without a name is skipped.
// src: PC_PDB_2019 0x140bc0480
void nsStartMenu_InputMapping::InputMappingCollector::operator()(const BSFixedString& arMappingName, int aiInputKey,
    unsigned int uiSortIndex)
{
    if (!nsStartMenu_InputMapping_CurrentMappingsA.GetIsElement(arMappingName)) {
        Scaleform::GFx::Value entry;
        BSFixedStringCS buttonName;
        BSTSingletonSDMBase_pinstanceS_116->GetButtonNameFromID(eDevice, aiInputKey, buttonName);
        if (buttonName.QLength() != 0) {
            Scaleform::GFx::Value text;
            rMovie.CreateObject(&entry, 0, 0, 0);
            UIUtils::CreateManagedString(rMovie, &text, arMappingName.QString());
            entry.SetMember("text", text);
            UIUtils::CreateManagedString(rMovie, &text, buttonName.QString());
            entry.SetMember(bUsePCKey ? "PCKeyName" : "buttonName", text);
            entry.SetMember("sortIndex", Scaleform::GFx::Value(uiSortIndex));
            entry.SetMember("buttonID", Scaleform::GFx::Value(aiInputKey));
            rEntryList.PushBack(entry);
            text.SetUndefined();
            nsStartMenu_InputMapping_CurrentMappingsA.Insert(arMappingName);
        }
    }
}
}   // namespace ns_nsStartMenu_InputMapping_InputMappingCollector_operator_call
#pragma pop_macro("SF_INLINE")

// @f4 0x140bc0830
namespace ns_BSTSetBase_GetIsElement_BSFixedString {
namespace BSStringPool
{
	struct Entry;
}

class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	BSFixedString& operator=(const BSFixedString& arString);

	bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

	BSStringPool::Entry* pData;
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, uint64_t auiValue, unsigned int auiSeed);
}

struct BSTScatterTableDefaultHashPolicy
{
	template <class Key> unsigned int operator()(const Key& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, *(const uint64_t*)&arKey, 0);
		return uiHash;
	}
};

struct BSTScatterTableHeapAllocator
{
	uint64_t uiPad;
	void* pEntries;
};

struct BSTSetKeyValuePolicy;

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, int MinSize> class BSTScatterTable
{
public:
	struct Entry
	{
		Value Value;
		Entry* pNext;
	};

	bool GetAt(const Key& arKey, Value& arValue) const
	{
		const unsigned int uiHash = HashPolicy()(arKey);
		const Entry* pentry = 0;
		const Entry* pentries = (const Entry*)Allocator_.pEntries;
		if (pentries)
		{
			const Entry* pcur = &pentries[uiHash & (uiCapacity - 1)];
			if (pcur && pcur->pNext)
			{
				do
				{
					if (pcur->Value == arKey)
					{
						pentry = pcur;
						break;
					}
					pcur = pcur->pNext;
				} while (pcur && pcur != pSentinel);
			}
		}
		const bool bfound = pentry != 0;
		if (bfound)
			arValue = pentry->Value;
		return bfound;
	}

	uint32_t uiPad00;
	uint32_t uiCapacity;
	uint32_t uiFree;
	uint32_t uiGood;
	const Entry* pSentinel;
	Allocator Allocator_;
};

template <class Key, class HashPolicy, class Allocator> struct BSTSetTraits
{
	char cTraits;
};

template <class Traits> class BSTSetBase;

template <class Key, class HashPolicy, class Allocator>
class BSTSetBase<BSTSetTraits<Key, HashPolicy, Allocator> >
	: public BSTSetTraits<Key, HashPolicy, Allocator>,
	  public BSTScatterTable<Key, Key, BSTSetKeyValuePolicy, HashPolicy, Allocator, 8>
{
public:
	bool GetIsElement(const Key& arElem) const;
};

// src: PC_PDB_2019 0x140bc0830
template <class Key, class HashPolicy, class Allocator>
bool BSTSetBase<BSTSetTraits<Key, HashPolicy, Allocator> >::GetIsElement(const Key& arElem) const
{
	Key scratch;
	return this->GetAt(arElem, scratch);
}

template class BSTSetBase<BSTSetTraits<BSFixedString, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >;
}   // namespace ns_BSTSetBase_GetIsElement_BSFixedString
