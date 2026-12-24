// Functions of shared/facegen/BSFaceGenNiNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140686020
namespace ns_BSFaceGenNiNode_ClearMorphingDataFromChildren {
// Reasoned: calls BSVisit_TraverseScenegraphGeometries_DoClearMorphingData with a scratch output it does not use.
struct BSFaceGenNiNode_ClearMorphingDataFromChildren_Object
{
    uint32_t BSVisit_TraverseScenegraphGeometries_DoClearMorphingData(uint32_t* out);
    uint32_t BSFaceGenNiNode_ClearMorphingDataFromChildren();
};

uint32_t BSFaceGenNiNode_ClearMorphingDataFromChildren_Object::BSFaceGenNiNode_ClearMorphingDataFromChildren()
{
    uint32_t scratch;
    return BSVisit_TraverseScenegraphGeometries_DoClearMorphingData(&scratch);
}
}   // namespace ns_BSFaceGenNiNode_ClearMorphingDataFromChildren

// @f4 0x140686270
namespace ns_lambda_2e2ed5c7_operator_call {
extern "C" int __cdecl atexit(void(__cdecl*)(void)) throw();

void BSFixedString_ctor_char(BSFixedString* apThis, const char* apString) throw();
unsigned int BSFixedString_QLength(const BSFixedString* apThis) throw();
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
void __cdecl atexit_BSFixedString_QEmptyString_empty();

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];

class NiAVObject {
public:
	virtual void Unk00();
	char unk08[0x8];
	BSFixedString m_name;
};

class NiNode {
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

class BSFaceGenModelExtraData {
public:
	char unk00[0x20];
	BSFixedString BoneNames[0x80];

	const BSFixedString& GetBoneNameInline(unsigned int auiIndex) const
	{
		if (auiIndex < 0x80)
			return BoneNames[auiIndex];
		if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
			BSFixedString_QEmptyString_local_static_guard |= 1;
			BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
			atexit(atexit_BSFixedString_QEmptyString_empty);
		}
		return BSFixedString_QEmptyString_empty;
	}
};

const BSFixedString& BSFaceGenModelExtraData_GetBoneName(BSFaceGenModelExtraData* apThis, unsigned int auiIndex) throw();

struct ScatterEntry {
	BSFixedString key;
	NiAVObject* value;
	ScatterEntry* pNext;
};

struct NoOpPreviousValueFunctor {
};

struct ScatterKernel {
	unsigned int unk00;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiLastFree;
	ScatterEntry* pSentinel;
	void* pAllocator;
	ScatterEntry* pEntries;

	void SetAt(const BSFixedString& arKey, NiAVObject* aValue);
};

bool BSTScatterTableKernel_SetAt_BSFaceGenNiNode(ScatterKernel* apThis, ScatterEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, NiAVObject* const& arValue, NoOpPreviousValueFunctor& arFunctor) throw();
void BSTScatterTableBase_Rehash_BSFaceGenNiNode(ScatterKernel* apThis) throw();

__forceinline unsigned int HashName(const BSFixedString& arKey)
{
	unsigned int uiHash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(uiHash, (unsigned __int64)arKey.pData, 0);
	return uiHash;
}

__forceinline void ScatterKernel::SetAt(const BSFixedString& arKey, NiAVObject* aValue)
{
	NoOpPreviousValueFunctor kFunctor;
	unsigned int uiHash = HashName(arKey);
	while (!BSTScatterTableKernel_SetAt_BSFaceGenNiNode(this, pEntries, uiHash, arKey, aValue, kFunctor))
		BSTScatterTableBase_Rehash_BSFaceGenNiNode(this);
}

struct ScatterTable {
	void* unk00;
	ScatterKernel kKernel;

	__forceinline ScatterEntry* FindEntry(const BSFixedString& arKey) const
	{
		unsigned int uiHash = HashName(arKey);
		ScatterEntry* pResult = 0;
		if (kKernel.pEntries) {
			ScatterEntry* pEntry = &kKernel.pEntries[(kKernel.uiCapacity - 1) & uiHash];
			if (pEntry && pEntry->pNext) {
				do {
					if (pEntry->key.pData == arKey.pData) {
						pResult = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
					if (!pEntry)
						break;
				} while (pEntry != kKernel.pSentinel);
			}
		}
		return pResult;
	}

	__forceinline bool GetAt(const BSFixedString& arKey, NiAVObject*& arValue) const
	{
		ScatterEntry* pEntry = FindEntry(arKey);
		bool bFound = pEntry != 0;
		if (bFound)
			arValue = pEntry->value;
		return bFound;
	}

};

struct BoneOutput {
	char unk00[0x10];
	NiAVObject** ppBones;
	char unk18[0x10];
	void** ppTransforms;
};

namespace BSContainer {
enum ForEachResult {
	FER_STOP = 0,
	FER_CONTINUE = 1
};
}

struct BoneLambda {
	BSFaceGenModelExtraData*& pExtraData;
	unsigned int& uiIndex;
	ScatterTable& kTable;
	NiNode*& pRoot;
	BoneOutput*& pOutput;

	BSContainer::ForEachResult lambda_2e2ed5c7_operator_call(NiAVObject*& arBone) const;
};

// src: PC_PDB_2019 0x140686270
BSContainer::ForEachResult BoneLambda::lambda_2e2ed5c7_operator_call(NiAVObject*& arBone) const
{
	const BSFixedString* pbone;
	if (pExtraData && BSFixedString_QLength(&pExtraData->GetBoneNameInline(uiIndex)) != 0)
		pbone = &BSFaceGenModelExtraData_GetBoneName(pExtraData, uiIndex);
	else
		pbone = &arBone->m_name;
	NiAVObject* pObject;
	if (!kTable.GetAt(*pbone, pObject)) {
		pObject = pRoot->GetObjectByName(*pbone);
		kTable.kKernel.SetAt(*pbone, pObject);
	}
	if (pObject) {
		unsigned int uiBone = uiIndex;
		BoneOutput* pOut = pOutput;
		pOut->ppBones[uiBone] = pObject;
		pOut->ppTransforms[uiBone] = (char*)pObject + 0x70;
	}
	++uiIndex;
	return BSContainer::FER_CONTINUE;
}
}   // namespace ns_lambda_2e2ed5c7_operator_call

// @f4 0x140686480
namespace ns_lambda_1d0133c6_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_27;
void BSResource_Streamer_RescheduleEntry_ModelLoader_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1d0133c6_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_ModelLoader_2(&BSTSingletonSDMBase_pinstanceS_27->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_1d0133c6_operator_call

// @f4 0x140686510
namespace ns_lambda_3d331878_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_27;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(DispatchSink* sink, Record* record);

bool lambda_3d331878_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_27;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_3d331878_operator_call

// @f4 0x140686560
namespace ns_lambda_3d331878_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_27;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3d331878_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_27);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_3d331878_helper_func_cdecl

// @f4 0x140686600
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_2e2ed5c7 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_2e2ed5c7_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_2e2ed5c7(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_2e2ed5c7_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_2e2ed5c7

// @f4 0x140686680
namespace ns_BSTScatterTableKernel_GetAt_BSFaceGenNiNode {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSFaceGenNiNode(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSFaceGenNiNode(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSFaceGenNiNode

// @f4 0x140686710
namespace ns_BSTScatterTableBase_KillTable_BSFaceGenNiNode {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_BSFaceGenNiNode(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFaceGenNiNode

// @f4 0x1406867b0
namespace ns_BSTScatterTableKernel_SetAt_BSFaceGenNiNode {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSFaceGenNiNode(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFaceGenNiNode(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFaceGenNiNode(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFaceGenNiNode(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFaceGenNiNode(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSFaceGenNiNode(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSFaceGenNiNode(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFaceGenNiNode

// @f4 0x140686920
namespace ns_BSTScatterTableBase_SetAtImpl_BSFaceGenNiNode {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_BSFaceGenNiNode(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_BSFaceGenNiNode(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_BSFaceGenNiNode(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey(*key);
    while (!BSTScatterTableKernel_SetAt_BSFaceGenNiNode(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash_BSFaceGenNiNode(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFaceGenNiNode

// @f4 0x1406869b0
namespace ns_BSVisit_TraverseScenegraphGeometries_DoClearMorphingData {
// Walks a scene graph depth first and hands every geometry to the visitor until the visitor asks to stop.
// This instance removes the morphing extra data from every geometry.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSFixedString;
class NiAlphaProperty;

// src: PC_PDB_2019 (BSVisit::BSVisitControl)
namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
}

// The root of the scene-graph classes.  src: RTTI (NiObject); virtual function names: modding community
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject {
public:
    // src: PC_PDB_2019 0x141b97a60
    bool RemoveExtraData(const BSFixedString& kKey);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObjectNET {
public:
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
};

// src: PC_PDB_2019 (class name)
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

// src: RTTI (BSGeometry)
class BSGeometry : public NiAVObject {
public:
    uint64_t unk120;
    uint64_t unk128;
    NiPointer<NiAlphaProperty> alphaProperty;  // 130
};

// Extra data names of the face morphing data.
extern BSFixedString BSFaceGenBaseMorphExtraData_sTag;
extern BSFixedString BSFaceGenModelExtraData_sTag;

// src: PC_PDB_2019 (DoClearMorphingData)
class DoClearMorphingData {
public:
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        apGeometry->RemoveExtraData(BSFaceGenBaseMorphExtraData_sTag);
        apGeometry->RemoveExtraData(BSFaceGenModelExtraData_sTag);
        return BSVisit::kContinue;
    }
};

namespace BSVisit {
// src: PC_PDB_2019 0x1406869b0
template <class T>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, T& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        BSGeometry* geometry = apAVObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                unsigned int count = node->GetArrayCount();
                for (unsigned int i = 0; i < count && result != kStop; ++i) {
                    result = TraverseScenegraphGeometries(node->GetAt(i), visitor);
                }
            }
        }
    }
    return result;
}

template BSVisitControl TraverseScenegraphGeometries<DoClearMorphingData>(NiAVObject* apAVObject,
                                                                          DoClearMorphingData& visitor);
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoClearMorphingData

// @f4 0x140686a90
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_NiAVObject_ctor {
void BSTScatterTableBase_ctor_BSFaceGenNiNode(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_NiAVObject_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BSFaceGenNiNode(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_NiAVObject_ctor

// @f4 0x140686ab0
namespace ns_BSTHashMapBase_ctor_BSFaceGenNiNode {
void BSTScatterTableBase_ctor_BSFaceGenNiNode(void*);

void* BSTHashMapBase_ctor_BSFaceGenNiNode(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFaceGenNiNode(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFaceGenNiNode

// @f4 0x140686ad0
namespace ns_BSTScatterTableBase_ctor_BSFaceGenNiNode {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_144;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_144),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFaceGenNiNode

// @f4 0x140686bc0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_ctor {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_ctor

// @f4 0x140686bf0
namespace ns_BSTScatterTableEntry_ctor_BSFaceGenNiNode {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSFaceGenNiNode(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSFaceGenNiNode(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFaceGenNiNode

// @f4 0x140686c80
namespace ns_BSTScatterTableScrapAllocator_ctor_BSFaceGenNiNode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSFaceGenNiNode(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSFaceGenNiNode

// @f4 0x140686cc0
namespace ns_BSTScrapHashMap_BSFixedString_NiAVObject_ctor {
void BSTScatterTableBase_ctor_BSFaceGenNiNode(void*);

void* BSTScrapHashMap_BSFixedString_NiAVObject_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFaceGenNiNode(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_NiAVObject_ctor

// @f4 0x140686d70
namespace ns_BSTScatterTableBase_dtor_BSFaceGenNiNode {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct EntryPool;
void BSTScatterTableKernel_NoOpFunctor_BSFaceGenNiNode(Entry* entry, void** value);
void BSFixedString_dtor(Entry* entry);
void ScrapHeap_Deallocate(EntryPool* pool, Entry* entries);

struct EntryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const Entry* chainEnd;
    EntryPool* pool;
    Entry* entries;
};

void BSTScatterTableBase_dtor_BSFaceGenNiNode(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFaceGenNiNode(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->pool, table->entries);
        table->capacity = table->freeCount = 0;
        table->entries = 0;
        table->nextProbe = 0;
    }
    else
    {
        table->capacity = table->freeCount = 0;
        table->nextProbe = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFaceGenNiNode

// @f4 0x140686e80
namespace ns_NiPointer_BSFaceGenAnimationData_operator_assign_NiPointer_BSFaceGenAnimationData {
// Private stand-in for NiPointer_BSFaceGenAnimationData_operator_assign_NiPointer_BSFaceGenAnimationData (Q5 debt until a shared header lands):
// a reference-counted object; the count lives at +0x8.
class Counted {
public:
    virtual void acquire();              // vft[0]
    virtual void release();              // vft[1] — called when the count drops
    long refCount;                 // 0x08
};

class Handle {
public:
    Counted* target;               // 0x00
};

// Shared-reference assignment: retain the new object, reseat, then release
// the previous one, destroying it when the last reference drops.
Handle* NiPointer_BSFaceGenAnimationData_operator_assign_NiPointer_BSFaceGenAnimationData(Handle* self, Handle* other)
{
    Counted* next = other->target;
    Counted* previous = self->target;

    if (previous != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->refCount);
        }
        self->target = next;
        if (previous != NULL) {
            if (_InterlockedDecrement(&previous->refCount) == 0) {
                previous->release();
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSFaceGenAnimationData_operator_assign_NiPointer_BSFaceGenAnimationData

// @f4 0x140686ec0
namespace ns_NiPointer_BSFaceGenAnimationData_operator_assign_BSFaceGenAnimationData {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSFaceGenAnimationData_operator_assign_BSFaceGenAnimationData(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSFaceGenAnimationData_operator_assign_BSFaceGenAnimationData

// @f4 0x140686f20
namespace ns_DoClearMorphingData_operator_call {
extern unsigned char BSFaceGenModelExtraData_sTag[];
extern unsigned char BSFaceGenBaseMorphExtraData_sTag[];
void NiObjectNET_RemoveExtraData(void*, void*);

int DoClearMorphingData_operator_call(void* apArg1, void* apArg2)
{
    NiObjectNET_RemoveExtraData(apArg2, BSFaceGenBaseMorphExtraData_sTag);
    NiObjectNET_RemoveExtraData(apArg2, BSFaceGenModelExtraData_sTag);
    return 0;
}
}   // namespace ns_DoClearMorphingData_operator_call

// @f4 0x140686f50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFaceGenNiNode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFaceGenNiNode(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFaceGenNiNode

// @f4 0x140686fb0
namespace ns_BSFaceGenNiNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSFaceGenNiNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenNiNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFaceGenNiNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSFaceGenNiNode_scalar_deleting_dtor

// @f4 0x140687040
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFaceGenNiNode {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSFaceGenNiNode(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFaceGenNiNode

// @f4 0x1406870c0
namespace ns_BSTScatterTableKernel_GetAt_BSFaceGenNiNode_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSFaceGenNiNode_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSFaceGenNiNode_2

// @f4 0x140687120
namespace ns_BSTScatterTableBase_GetAtImpl_BSFaceGenNiNode {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSFaceGenNiNode(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFaceGenNiNode

// @f4 0x1406871d0
namespace ns_BSFaceGenModelExtraData_GetBoneName {
// Shared data and callees of this function (the unit supplies the same declarations).
extern const unsigned char string_2[];   // the "" literal BSFixedString::QEmptyString seeds from
extern unsigned char BSFixedString_QEmptyString_empty[];         // the shared empty BSFixedString
extern unsigned BSFixedString_QEmptyString_local_static_guard;                // its one-time-initialization guard

void BSFixedString_ctor_char(__int64, __int64);  // BSFixedString::BSFixedString(const char*)
void atexit_atonexit(__int64);           // atexit
void atexit_BSFixedString_QEmptyString_empty();                  // the empty string's dynamic atexit destructor

// An 8-byte string handle holding one const char*. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

// NiObject ends at 0x10, NiExtraData adds its name at 0x10. // src: F4SE
class NiExtraData
{
public:
	void* vfptr;             // the NiObject vtable
	unsigned int refCount;   // NiRefObject's reference count // src: CommonLibF4
	BSFixedString m_name;    // // src: F4SE
};

// Bone-name lookup data attached to face-gen models. // src: PDB 1.10.155
class BSFaceGenModelExtraData : public NiExtraData
{
public:
	void* spModel;                  // NiPointer<BSFaceGenModel>
	BSFixedString sBoneNames[128];  // one name slot per face bone
	const BSFixedString* GetBoneName(unsigned int auiBone);
};

// BSFaceGenModelExtraData::GetBoneName // src: PDB 1.10.155
// Returns the requested bone-name slot, or the shared empty string for an out-of-range index.
const BSFixedString* BSFaceGenModelExtraData::GetBoneName(unsigned int auiBone)
{
	if (auiBone < 0x80)
		return &sBoneNames[auiBone];

	// First use initializes the shared empty string and registers its destructor.
	if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
	{
		BSFixedString_QEmptyString_local_static_guard |= 1;
		BSFixedString_ctor_char((__int64)(BSFixedString*)BSFixedString_QEmptyString_empty, (__int64)string_2);
		atexit_atonexit((__int64)&atexit_BSFixedString_QEmptyString_empty);
	}
	return (const BSFixedString*)BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BSFaceGenModelExtraData_GetBoneName

// @f4 0x140687270
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFaceGenNiNode {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BSFaceGenNiNode(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFaceGenNiNode

// @f4 0x1406872d0
namespace ns_BSFaceGenNiNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSFaceGenNiNode_ms_RTTI;

class BSFaceGenNiNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenNiNode::GetRTTI() const
{
    return &BSFaceGenNiNode_ms_RTTI;
}
}   // namespace ns_BSFaceGenNiNode_GetRTTI

// @f4 0x1406872e0
namespace ns_BSFaceGenNiNode_GetSex {
// An object that keeps part of its state packed into a single word. Only that word is read here.
struct Flagged {
    uint8_t unknown00[0x17c];   // +0x00  the rest of the object, untouched here
    uint16_t flags;             // +0x17c  the packed state, several flags to a word
};

// Whether this one flag is raised. The flag is the fourteenth bit of the packed word, so the word is
// read as it stands and brought down until the flag is the low bit of what remains, and the bit left
// over is the answer. Raised reads as one, anything else as zero.
uint32_t BSFaceGenNiNode_GetSex(Flagged* self)
{
    uint8_t lowered = self->flags >> 13;
    return lowered & 1;
}
}   // namespace ns_BSFaceGenNiNode_GetSex

// @f4 0x1406872f0
namespace ns_BSTScatterTableKernel_HashToEntry_BSFaceGenNiNode {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSFaceGenNiNode(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSFaceGenNiNode

// @f4 0x140687310
namespace ns_BSTScatterTableKernel_HashToEntry_BSFaceGenNiNode_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSFaceGenNiNode_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSFaceGenNiNode_2

// @f4 0x140687330
namespace ns_BSTScatterTableKernel_HashToIndex_BSFaceGenNiNode {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSFaceGenNiNode(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSFaceGenNiNode

// @f4 0x140687340
namespace ns_BSTScatterTableKernel_InitializeTable_BSFaceGenNiNode {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BSFaceGenNiNode(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSFaceGenNiNode

// @f4 0x140687360
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFaceGenNiNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFaceGenNiNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFaceGenNiNode

// @f4 0x140687370
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QKey

// @f4 0x140687380
namespace ns_BSTScatterTableEntry_QKey_BSFaceGenNiNode {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BSFaceGenNiNode(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BSFaceGenNiNode

// @f4 0x140687390
namespace ns_BSFaceGenManager_QLodDistance {
extern float BSFaceGenManager_fLodDistance_uValue_str;

float BSFaceGenManager_QLodDistance()
{
    return BSFaceGenManager_fLodDistance_uValue_str;
}
}   // namespace ns_BSFaceGenManager_QLodDistance

// @f4 0x1406873a0
namespace ns_BSFaceGenManager_QTalkingLodDistance {
extern float BSFaceGenManager_fTalkingDistance_uValue_str;

float BSFaceGenManager_QTalkingLodDistance()
{
    return BSFaceGenManager_fTalkingDistance_uValue_str;
}
}   // namespace ns_BSFaceGenManager_QTalkingLodDistance

// @f4 0x1406873b0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFaceGenNiNode {
extern void* BSTScatterTableKernel_deadbeef_144;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437341e0.
void* BSTScatterTableKernel_QTerminatorAddr_BSFaceGenNiNode()
{
    return &BSTScatterTableKernel_deadbeef_144;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFaceGenNiNode

// @f4 0x1406873c0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QValue

// @f4 0x1406873d0
namespace ns_BSTScatterTableEntry_QValue_BSFaceGenNiNode {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFaceGenNiNode(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFaceGenNiNode

// @f4 0x1406873e0
namespace ns_BSTScatterTableBase_Rehash_BSFaceGenNiNode {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BSFaceGenNiNode();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSFaceGenNiNode_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BSFaceGenNiNode()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate_u_int64_u_int64(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSFaceGenNiNode_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFaceGenNiNode

// @f4 0x140687510
namespace ns_BSTScatterTableKernel_SetAt_BSFaceGenNiNode_2 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFaceGenNiNode(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFaceGenNiNode_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFaceGenNiNode(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFaceGenNiNode_2

// @f4 0x140687660
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSFaceGenNiNode {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFaceGenNiNode(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFaceGenNiNode(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSFaceGenNiNode(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFaceGenNiNode(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSFaceGenNiNode(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiAVObject_BSFaceGenNiNode

// @f4 0x142a541e0
namespace ns_init_BSFaceGenNiNode_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSFaceGenNiNode_ms_RTTI;
extern uint8_t NiNode_ms_RTTI;
}

// src: string BSFaceGenNiNode; registers this Gamebryo type.
void RegisterType_BSFaceGenNiNode()
{
    NiRTTI_ctor(&BSFaceGenNiNode_ms_RTTI, "BSFaceGenNiNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSFaceGenNiNode_ms_RTTI
