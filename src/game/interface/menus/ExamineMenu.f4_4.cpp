// Functions of game/interface/menus/ExamineMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x140b1f640
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_GetCurrent3D {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b1f640 (function name)
// src: PDB 1.10.155 (class, struct, member and method names and the layouts of the stand-in types; untouched ranges are gaps
// named by their offset)

// src: PDB 1.10.155 (base; the size, 0x10)
// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    uint8_t unknown028[0xF8];
};

// src: PDB 1.10.155 (base; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    uint8_t unknown120[0x20];
};

// src: PDB 1.10.155 (class template, member, the default and copy constructors, the destructor, the conversion, Acquire and
// Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    operator TObject*() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template over the shared allocator and base: operator[] and GetLast)
template <class TElement, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const TElement& operator[](unsigned int aiIndex) const { return static_cast<const TElement*>(this->QBuffer())[aiIndex]; }

    const TElement& GetLast() const { return (*this)[size - 1]; }
};

namespace BSModelDB
{
    struct DBTraits;
}

// src: PDB 1.10.155 (class template, member, Get)
template <class TAtomic>
class BSTAtomicValue
{
public:
    TAtomic Get() const { return Value; }

protected:
    TAtomic Value;
};

namespace BSResource
{
    template <class TTraits>
    class EntryDB;

    // src: PDB 1.10.155 (struct template, its nested struct)
    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (struct, members, QCtrl)
    struct EntryBase
    {
    public:
        unsigned int QCtrl() const { return Ctrl.Get(); }

    protected:
        uint8_t unknown000[0xc];
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (class template, base, members, QData)
    template <class TStored, class TArgs>
    class Entry : public EntryBase
    {
    public:
        const TStored& QData() const { return Data; }

    private:
        Entry* pNext;  // 18
        TStored Data;  // 20
        unsigned int UserFlags;  // 28
    };

    // src: PDB 1.10.155 (class template, member, GetPtr and operator->)
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* GetPtr() const { return pEntry; }
        TEntry* operator->() const { return pEntry; }

    private:
        TEntry* pEntry;
    };

    // src: PDB 1.10.155 (function template; no shared-map name). The handle's entry is available when its state bits (the
    // top nibble's low three bits) hold one of the two loaded states, 3 or 4 (literals in our words).
    template <class TEntry, class TDB>
    bool QAvailable(const RHandleType<TEntry, TDB>& arHandle)
    {
        bool bAvailable = false;
        if (arHandle.GetPtr())
        {
            const unsigned int uiState = arHandle->QCtrl() & 0x70000000;
            bAvailable = uiState == 0x30000000 || uiState == 0x40000000;
        }
        return bAvailable;
    }
}

// src: PDB 1.10.155 (base, the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (members, QObject; the size, 0x10)
class BGSInventoryItem
{
public:
    TESBoundObject* QObject() const { return pObject; }

private:
    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (member; the size, 0x40)
struct BaseLoadedInventoryModel
{
    uint8_t unknown000[0x10];
    NiPointer<NiAVObject> spModel;  // 10
    uint8_t unknown018[0x28];
};

// src: PDB 1.10.155 (base; the size, 0xA0)
struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
    uint8_t unknown040[0x60];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10). The PDB's base class is left out: the virtual destructor
// and the gap stand for its bytes.
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PC_PDB_2019 0x14128b450 (GetModelAvailable); src: PDB 1.10.155 (base, member, GetLastInventoryModel; the size, 0x140)
class Inventory3DManager : public BSInputEventUser
{
public:
    bool GetModelAvailable() const;

    const LoadedInventoryModel* GetLastInventoryModel() const
    {
        return LoadedModelsA.size > 0 ? &LoadedModelsA.GetLast() : 0;
    }

    uint8_t unknown010[0x20];

protected:
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;  // 30

public:
    uint8_t unknown048[0xF8];
};

// src: PDB 1.10.155 (bases; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    uint8_t unknown020[0x50];
};

// src: PDB 1.10.155 (base; the size, 0xE0)
class GameMenuBase : public IMenu
{
public:
    uint8_t unknown070[0x70];
};

// src: PDB 1.10.155 (base, member; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    uint8_t unknown0E0[0x30];

protected:
    Inventory3DManager _3DModelManager;  // 110

public:
    uint8_t unknown250[0xF0];
};

// src: PC_PDB_2019 0x140b1f7c0, 0x140b1f640 (GetCurrent3DLoaded, GetCurrent3D); src: PDB 1.10.155 (base, members; the size,
// 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    virtual NiAVObject* GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;

public:
    uint8_t unknown340[0x208];

protected:
    BGSInventoryItem ModdedInventoryItem;  // 548

public:
    uint8_t unknown558[0x38];

private:
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits,
        BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hattachPointSource3D;  // 590

public:
    uint8_t unknown598[0x278];
};

NiAVObject* ExamineMenu::GetCurrent3D() const
{
    NiAVObject* pCurrent3D = 0;
    const TESBoundObject* pBaseObject = ModdedInventoryItem.QObject();
    if (pBaseObject && pBaseObject->cFormType == 29)  // armor: its 3D is the attach-point source model
        pCurrent3D = BSResource::QAvailable(hattachPointSource3D) ? hattachPointSource3D->QData() : NiPointer<NiNode>();
    else
        pCurrent3D = _3DModelManager.GetModelAvailable() ? _3DModelManager.GetLastInventoryModel()->spModel : NiPointer<NiAVObject>();
    return pCurrent3D;
}
}   // namespace ns_ExamineMenu_GetCurrent3D
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140b22da0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_lambda_aaf486ae_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// BSFixedString::BSFixedString(const char*) and ~BSFixedString, on the shared layout
BSFixedString* BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
void BSFixedString_dtor(BSFixedString* apString);

class NiNode;

class NiAVObject : public NiRefObject
{
public:
	virtual void Unk10();
	virtual void Unk18();
	virtual NiNode* IsNode();   // 20
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual void Unk60();
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual void Unk88();
	virtual void Unk90();
	virtual void Unk98();
	virtual void UnkA0();
	virtual void UnkA8();
	virtual void UnkB0();
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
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
	virtual NiAVObject* GetObjectByName(const BSFixedString& arName);   // 170

	static void* operator new(size_t auiSize);
	static void operator delete(void* apMemory);
};

class NiNode : public NiAVObject
{
public:
	NiNode(unsigned int auiChildCount);

	char pad010[0x130];
};

// NiObjectNET::SetName
void NiObjectNET_SetName_NiObjectNET_2(NiAVObject* apObject, const BSFixedString& arName);

// A counted reference to a Gamebryo object.
template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	NiPointer(T* apObject) : m_pObject(apObject)
	{
		if (m_pObject)
			m_pObject->IncRefCount();
	}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

class BGSKeyword
{
public:
	virtual ~BGSKeyword();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual void Unk60();
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual void Unk88();
	virtual void Unk90();
	virtual void Unk98();
	virtual void UnkA0();
	virtual void UnkA8();
	virtual void UnkB0();
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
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
	virtual void Unk1A0();
	virtual void Unk1A8();
	virtual void Unk1B0();
	virtual void Unk1B8();
	virtual void Unk1C0();
	virtual void Unk1C8();
	virtual const char* GetFormEditorID() const;   // 1D0
	const char* GetDisplayName() const;
};

template <class T1, class T2>
struct BSTTuple
{
	BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

	T1 first;    // 00
	T2 second;   // 08
};

typedef BSTTuple<NiAVObject*, const BGSKeyword*> NodeKeyword;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool Insert(uint32_t auiIndex, const T& arItem)
	{
		if (!InsertUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QBuffer(), QAllocSize(), auiIndex,
		                         sizeof(T)))
			return false;
		new (static_cast<T*>(QBuffer()) + auiIndex) T(arItem);
		return true;
	}

	template <class Less>
	void InsertSorted(const T& arItem, void* apContext);
};

// The sort order of the keyword nodes (a lambda in the game).
struct NodeKeywordLess
{
	NodeKeywordLess() {}
};

// FindFirstGreaterEqualSorted<BSTTuple<NiAVObject*, const BGSKeyword*>, ...>
uint32_t FindFirstGreaterEqualSorted_ExamineMenu_2(BSTArray<NodeKeyword>* apArray, const NodeKeyword& arItem, void* apContext,
                       const NodeKeywordLess& arLess);

template <class T>
template <class Less>
void BSTArray<T>::InsertSorted(const T& arItem, void* apContext)
{
	uint32_t uiIndex = FindFirstGreaterEqualSorted_ExamineMenu_2(this, arItem, apContext, Less());
	if (uiIndex != 0xFFFFFFFF)
		Insert(uiIndex, arItem);
}

class ExamineMenu
{
public:
	virtual ~ExamineMenu();
	virtual void Unk8();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual void Unk60();
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual void Unk88();
	virtual void Unk90();
	virtual void Unk98();
	virtual void UnkA0();
	virtual void UnkA8();
	virtual void UnkB0();
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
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
	virtual NiAVObject* GetPreviewRoot();   // 198
	virtual void Unk1A0();
	virtual void Unk1A8();
	virtual void Unk1B0();
	virtual void Unk1B8();
	virtual void Unk1C0();
	virtual void Unk1C8();
	virtual void Unk1D0();
	virtual void Unk1D8();
	virtual void Unk1E0();
	virtual void Unk1E8();
	virtual void Unk1F0();
	virtual void Unk1F8();
	virtual void Unk200();
	virtual void Unk208();
	virtual void Unk210();
	virtual void Unk218();
	virtual void Unk220();
	virtual bool IsKeywordShown(const BGSKeyword* apKeyword);   // 228

	char pad008[0x438];
	BSTArray<NodeKeyword> KeywordNodesA;   // 440
};

class TaskQueueInterface
{
public:
	void QueueNodeAttach(NiAVObject* __restrict apObject, NiNode* __restrict apParent, bool abFirst, bool abForce);
};

// Q14: the task queue, a global without a name in the symbol map
extern TaskQueueInterface* TaskQueueInterface_pInstance;


// The captures of the lambda ExamineMenu runs over an item's keywords.
struct KeywordNodeClosure
{
	ExamineMenu* pMenu;   // 00
	void* pContext;       // 08

	int lambda_aaf486ae_operator_call(const BGSKeyword* aKeyword) const;
};

// src: PC_PDB_2019 0x140b22da0 (<lambda_aaf486ae635a32037f39251aafe5c0ac>::operator())
// Finds or makes the preview node named after the keyword (the part of its editor ID after the last '_') and files it,
// with the keyword, in the menu's sorted list.
int KeywordNodeClosure::lambda_aaf486ae_operator_call(const BGSKeyword* aKeyword) const
{
	NiPointer<NiAVObject> spRoot;
	const char* pName = aKeyword->GetFormEditorID();
	const char* p = pName;
	for (int c = *p++; c; c = *p++)
		if (c == '_')
			pName = p;


	spRoot = pMenu->GetPreviewRoot();
	if (spRoot && pName && *pName)
	{
		char nodeName[260] = "\0";
		strcpy_s(nodeName, 260, "P-");
		strcat_s(nodeName, 260, pName);
		if (pMenu->IsKeywordShown(aKeyword))
		{
			BSFixedString kName;
			NiAVObject* pNode = spRoot->GetObjectByName(*BSFixedString_ctor_char(&kName, nodeName));
			BSFixedString_dtor(&kName);
			if (pNode)
			{
				if (strlen(aKeyword->GetDisplayName()))
				{
					pMenu->KeywordNodesA.InsertSorted<NodeKeywordLess>(NodeKeyword(pNode, aKeyword), pContext);
				}
			}
			else
			{
				NiNode* pNewNode = new NiNode(0);
				TaskQueueInterface* pQueue = TaskQueueInterface_pInstance;
				pQueue->QueueNodeAttach(pNewNode, spRoot->IsNode(), true, false);
				BSFixedString kNewName;
				NiObjectNET_SetName_NiObjectNET_2(pNewNode, *BSFixedString_ctor_char(&kNewName, nodeName));
				BSFixedString_dtor(&kNewName);
				pMenu->KeywordNodesA.InsertSorted<NodeKeywordLess>(NodeKeyword(pNewNode, aKeyword), pContext);
			}
		}
	}
	return 1;
}
}   // namespace ns_lambda_aaf486ae_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
