// Functions of gamebryo/corelibs/nimain/NiObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <windows.h>
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/ConstructedObject.h"
#include "shared/OwnedRef.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/NiBinaryStream.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "NiObject.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "NiRefObject.h"

// @f4 0x141b94990  gamebryo/corelibs/nimain/NiObject.cpp:150
namespace ns_NiObject_CreateClone {
class BGSRetargetOnDeleteExtraData;

BGSRetargetOnDeleteExtraData* NiObject_CreateClone(BGSRetargetOnDeleteExtraData* self)
{
    return self;
}
}   // namespace ns_NiObject_CreateClone

// @f4 0x141b949a0  gamebryo/corelibs/nimain/NiObject.cpp:174
namespace ns_NiObject_CopyMembers {
struct NiCloningProcess;
struct BSTScatterTableBase;

struct NiCloningProcess
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct BSTScatterTableBase
{
    uint8_t pad0[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_uint64(void*, void*, int);
unsigned char BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor(BSTScatterTableBase*, void*, unsigned int, void*, void*, void*);
void BSTScatterTableBase_Rehash_NiObject_BSTScatterTableHeapAllocator_256(BSTScatterTableBase*);

void NiObject_CopyMembers(NiObject* apArg1, NiObject* pDest, NiCloningProcess& apArg3)
{
    void* tmp;
    uint32_t tmp2;
    char tmp3;
    tmp = apArg1;
    BSTScatterTableBase* sub = (BSTScatterTableBase*)&apArg3.m8;
    BSCRC32_GenerateCRC_uint64(&tmp2, apArg1, 0);
    int value2 = tmp2;
    if (0 == (BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor(sub, sub->pTable, tmp2, &tmp, &pDest, &tmp3)))
    {
        do
        {
            BSTScatterTableBase_Rehash_NiObject_BSTScatterTableHeapAllocator_256(sub);
        } while (0 == (BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor(sub, sub->pTable, value2, &tmp, &pDest, &tmp3)));
    }
}
}   // namespace ns_NiObject_CopyMembers

// @f4 0x141b94a40  gamebryo/corelibs/nimain/NiObject.cpp:251
namespace ns_NiObject_LoadBinary {
class BSPortal;

// src: RTTI (slot 27 of BSPortal's vtable, shared with 30 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiObject_LoadBinary(BSPortal* object)
{
}
}   // namespace ns_NiObject_LoadBinary

// @f4 0x141b94a50  gamebryo/corelibs/nimain/NiObject.cpp:255
namespace ns_NiObject_LinkObject {
class BSPortal;

// src: RTTI (slot 28 of BSPortal's vtable, shared with 30 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiObject_LinkObject(BSPortal* object)
{
}
}   // namespace ns_NiObject_LinkObject

// @f4 0x141b94a60  gamebryo/corelibs/nimain/NiObject.cpp:263
namespace ns_NiObject_RegisterStreamables {
// Registers an object with a stream for saving.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;



// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* m_pkOstr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();
    bool NiObject_RegisterStreamables(NiStream& stream);   // NiObject::RegisterStreamables (src: CommonLibF4 NiObject.h, slot 1D)
};

bool NiObject::NiObject_RegisterStreamables(NiStream& stream)
{
    return stream.RegisterSaveObject(this);
}
}   // namespace ns_NiObject_RegisterStreamables

// @f4 0x141b94a80  gamebryo/corelibs/nimain/NiObject.cpp:271
namespace ns_NiObject_SaveBinary {
class BSPortal;

// src: RTTI (slot 30 of BSPortal's vtable, shared with 30 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiObject_SaveBinary(BSPortal* object)
{
}
}   // namespace ns_NiObject_SaveBinary

// @f4 0x141b94a90  gamebryo/corelibs/nimain/NiObject.cpp:285
namespace ns_NiObject_IsEqual {
// Two objects are equal at this level when the other exists and both have the same runtime type name.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: CommonLibF4 NiRTTI.h
class NiRTTI
{
public:
    const char* name;
    const NiRTTI* baseRTTI;
};
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool NiObject_IsEqual(NiObject* object);   // NiObject::IsEqual itself (src: CommonLibF4 NiObject.h, slot 0x1F)

    unsigned char unknown008[0x8];
};


bool NiObject::NiObject_IsEqual(NiObject* pObject)
{
    if (!pObject)
        return false;
    const char* otherName = pObject->GetRTTI()->name;
    if (strcmp(GetRTTI()->name, otherName) != 0)
        return false;
    return true;
}
}   // namespace ns_NiObject_IsEqual

// @f4 0x141b94be0  gamebryo/corelibs/nimain/NiObject.cpp:140
struct NiObject_Clone_NiCloningProcess_Object;

typedef void* (NiObject_Clone_NiCloningProcess_Method)(NiObject_Clone_NiCloningProcess_Object*, void*);

struct NiObject_Clone_NiCloningProcess_Vtable {
    uint8_t unk00[0xd0];
    NiObject_Clone_NiCloningProcess_Method* method_d0;
    uint8_t unk_d8[0x100 - 0xd8];
    NiObject_Clone_NiCloningProcess_Method* method_100;
};

struct NiObject_Clone_NiCloningProcess_Object {
    NiObject_Clone_NiCloningProcess_Vtable* vtable;
};

extern "C" void* NiObject_Clone_NiCloningProcess(NiObject_Clone_NiCloningProcess_Object* self, void* arg)
{
    NiObject_Clone_NiCloningProcess_Vtable* vtable = self->vtable;
    void* pClone = vtable->method_d0(self, arg);
    NiObject_Clone_NiCloningProcess_Vtable* vtable2 = self->vtable;
    vtable2->method_100(self, arg);
    return pClone;
}

// @f4 0x141b94c30  gamebryo/corelibs/nimain/NiObject.cpp:156
namespace ns_NiObject_CreateSharedClone {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class NiObject;

struct NiCloningProcess_TableType_NiObject_ptr_NiObject_ptr {
	struct Entry {
		NiObject* Key;
		NiObject* Value;
		Entry* pNext;
	};
	Entry* find(Entry* apEntries, unsigned int auiHash, NiObject* const* apKey) const
	{
		Entry* result = 0;
		if (apEntries) {
			Entry* e = &apEntries[auiHash & (uiSize - 1)];
			if (e && e->pNext) {
				do {
					if (e->Key == *apKey) {
						result = e;
						break;
					}
					e = e->pNext;
				} while (e && e != pTerminator);
			}
		}
		return result;
	}
	static unsigned int CalcHash(NiObject* key)
	{
		unsigned int hash;
		BSCRC32::GenerateCRC(hash, (unsigned __int64)key, 0);
		return hash;
	}
	bool GetAt(NiObject* const& key, NiObject*& value) const
	{
		Entry* e = find(pTable, CalcHash(key), &key);
		bool found = e != 0;
		if (found)
			value = e->Value;
		return found;
	}

	unsigned int pad00;
	unsigned int uiSize;
	unsigned __int64 pad08;
	Entry* pTerminator;
	unsigned __int64 pad18;
	Entry* pTable;
};
struct NiCloningProcess {
	void* pad00;
	NiCloningProcess_TableType_NiObject_ptr_NiObject_ptr cloneMap;
};

class NiObject {
public:
	virtual void v0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void v3();
	virtual void v4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual NiObject* CreateClone(NiCloningProcess& kCloning);
	NiObject* CreateSharedClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141b94c30
NiObject* NiObject::CreateSharedClone(NiCloningProcess& kCloning)
{
	NiObject* pClone;
	if (kCloning.cloneMap.GetAt(this, pClone))
		return pClone;
	return CreateClone(kCloning);
}
}   // namespace ns_NiObject_CreateSharedClone

// @f4 0x141b94ce0  gamebryo/corelibs/nimain/NiObject.cpp:165
namespace ns_NiObject_ProcessClone {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class NiObject;


struct ProcessMapKernel_141b94ce0
{
    char pad00[0x20];
    void* pTable;                 // 0x20
};

struct NiCloningProcess
{
    char pad00[0x38];
    ProcessMapKernel_141b94ce0 kProcessMap;     // kernel of m_kProcessMap
};

// BSTScatterTableKernel<...NiObject*,bool...>::SetAt<NoOpPreviousValueFunctor>
bool BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor(ProcessMapKernel_141b94ce0* apTable, void* apEntries, unsigned int auiHash, NiObject* const* apKey, const bool* apValue, NoOpPreviousValueFunctor* apFunctor);
// BSTScatterTableBase<...>::Rehash (grow)
void BSTScatterTableBase_Rehash_NiObject_bool_256(ProcessMapKernel_141b94ce0* apTable);

class NiObject
{
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141b94ce0
void NiObject::ProcessClone(NiCloningProcess& kCloning)
{
    ProcessMapKernel_141b94ce0* pTable = &kCloning.kProcessMap;
    NiObject* pKey = this;
    bool bValue = true;
    NoOpPreviousValueFunctor kFunctor;
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)pKey, 0);
    unsigned int uiHash = uiCRC;
    if (!BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor(pTable, pTable->pTable, uiHash, &pKey, &bValue, &kFunctor))
    {
        do
        {
            BSTScatterTableBase_Rehash_NiObject_bool_256(pTable);
        } while (!BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor(pTable, pTable->pTable, uiHash, &pKey, &bValue, &kFunctor));
    }
}
}   // namespace ns_NiObject_ProcessClone

// @f4 0x141b94d80  gamebryo/corelibs/nimain/NiObject.cpp:208
namespace ns_NiObject_CreateDeepCopy {
extern const unsigned char DeepCopyStream_vftable[];

struct NiObject;

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiObject
{
    virtual void Unused0();
    virtual void DeleteThis();
    long m_uiRefCount;

    void CreateDeepCopy(NiPointer<NiObject>& aspObject); // src: PC_PDB_2019 0x141b94d80
};

struct NiStream
{
    const void* vtable;
    unsigned char unk08[0x358];
    NiObject** m_kTopObjects_m_pBase;
    unsigned char unk368[0x398];
};

void NiStream_ctor(NiStream* stream);
void NiStream_InsertObject(NiStream* stream, NiObject* source);
void NiStream_Save_uint64(NiStream* stream, void** buffer, unsigned __int64* size);
void NiStream_Load_uint64(NiStream* stream, void* buffer, unsigned __int64 size);
void NiStream_dtor(NiStream* stream);
void NiFree_NiMemoryDefines(void* ptr);

void NiObject::CreateDeepCopy(NiPointer<NiObject>& aspObject)
{
    NiStream stream;
    NiStream_ctor(&stream);
    stream.vtable = DeepCopyStream_vftable;
    NiStream_InsertObject(&stream, this);

    void* pBuffer = nullptr;
    unsigned __int64 uiBufferSize = 0;
    NiStream_Save_uint64(&stream, &pBuffer, &uiBufferSize);
    NiStream_Load_uint64(&stream, pBuffer, uiBufferSize);

    NiObject* copy = *stream.m_kTopObjects_m_pBase;
    if (copy)
        _InterlockedIncrement(&copy->m_uiRefCount);

    NiFree_NiMemoryDefines(pBuffer);

    NiObject* previous = aspObject.m_pObject;
    if (previous != copy)
    {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        aspObject.m_pObject = copy;
        if (previous)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    if (copy)
    {
        uint32_t newRefCount = _InterlockedDecrement(&copy->m_uiRefCount);
        if (newRefCount == 0)
            copy->DeleteThis();
    }

    NiStream_dtor(&stream);
}
}   // namespace ns_NiObject_CreateDeepCopy

// @f4 0x141b94e70  gamebryo/corelibs/nimain/NiObject.cpp:259
namespace ns_NiObject_PostLinkObject {
class BGSRetargetOnDeleteExtraData;

void NiObject_PostLinkObject(BGSRetargetOnDeleteExtraData*)
{
}
}   // namespace ns_NiObject_PostLinkObject

// @f4 0x141b94e80  gamebryo/corelibs/nimain/NiObject.cpp:275
namespace ns_NiObject_StreamCanSkip {
class BGSRetargetOnDeleteExtraData;

bool NiObject_StreamCanSkip(const BGSRetargetOnDeleteExtraData*)
{
    return false;
}
}   // namespace ns_NiObject_StreamCanSkip

// @f4 0x141b94e90  gamebryo/corelibs/nimain/NiObject.cpp:280
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void GetRTTI();
};


void NiObject_GetStreamableRTTI(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->GetRTTI();
    return;
}

// @f4 0x141b94ea0  gamebryo/corelibs/nimain/NiObject.cpp:107
namespace ns_NiObject_GetBlockAllocationSize {
class BGSRetargetOnDeleteExtraData;

int NiObject_GetBlockAllocationSize(const BGSRetargetOnDeleteExtraData*)
{
    return 0;
}
}   // namespace ns_NiObject_GetBlockAllocationSize

// @f4 0x141b94eb0  gamebryo/corelibs/nimain/NiObject.cpp:112
namespace ns_NiObject_GetGroup {
class BGSRetargetOnDeleteExtraData;

int NiObject_GetGroup(const BGSRetargetOnDeleteExtraData*)
{
    return 0;
}
}   // namespace ns_NiObject_GetGroup

// @f4 0x141b94ec0  gamebryo/corelibs/nimain/NiObject.cpp:117
namespace ns_NiObject_SetGroup {
class BGSRetargetOnDeleteExtraData;

void NiObject_SetGroup(BGSRetargetOnDeleteExtraData*)
{
}
}   // namespace ns_NiObject_SetGroup

// @f4 0x141b94ed0  gamebryo/corelibs/nimain/NiObject.cpp:123
namespace ns_NiObject_IsNiControllerManager {
class BGSRetargetOnDeleteExtraData;

int NiObject_IsNiControllerManager(const BGSRetargetOnDeleteExtraData*)
{
    return 0;
}
}   // namespace ns_NiObject_IsNiControllerManager

// @f4 0x141b94ee0  gamebryo/corelibs/nimain/NiObject.cpp:97
namespace ns_NiObject_ctor {
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char NiObject_vftable[];

NiObject* NiObject_ctor(NiObject* self)
{
    self->m_uiRefCount = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiObject_vftable);
    return self;
}
}   // namespace ns_NiObject_ctor

// @f4 0x141b94f10  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_NiObject: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_NiObject(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x141b94f30  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_NiObject_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_NiObject_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_NiObject_BSIntToType

// @f4 0x141b94f50  bscore/BSTScatterTable.h:342
struct Node {
    uint64_t Key;
    uint64_t Value;
    Node* pNext;
};

struct Map {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    Node* pTerminator;

    bool BSTScatterTableKernel_GetAt_NiObject(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_NiObject(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(uiSize - 1) & hash];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->Value;
    }
    return ok;
}

// @f4 0x141b94fc0  gamebryo/corelibs/nimain/NiStream.inl:22
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* m_pkIstr;

    void NiStreamLoadBinary_unsigned_int_NiStream(void* value);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_unsigned_int_NiStream(void* value)
{
    Stream* s = m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 4);
}

// @f4 0x141b94ff0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_NiObject_BSTScatterTableHeapAllocator_256(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiObject_BSTScatterTableHeapAllocator_256(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor

// @f4 0x141b95160  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_NiObject_ptr_bool
{
    uint64_t Key;
    uint8_t Value;
    BSTScatterTableEntry_NiObject_ptr_bool* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_NiObject_ptr_bool* pTerminator;
};

extern BSTScatterTableEntry_NiObject_ptr_bool* BSTScatterTableKernel_GetNewEntry_NiObject_bool_256(BSTScatterTableKernel* table, BSTScatterTableEntry_NiObject_ptr_bool* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_NiObject_ptr_bool* entry, BSTScatterTableEntry_NiObject_ptr_bool* next, const uint64_t* key, const uint8_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_NiObject_ptr_bool* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_NiObject_ptr_bool* start, const uint64_t* key)
{
    BSTScatterTableEntry_NiObject_ptr_bool* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_NiObject_ptr_bool* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint8_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_NiObject_ptr_bool* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_NiObject_ptr_bool* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_NiObject_ptr_bool* pentry = BSTScatterTableKernel_GetNewEntry_NiObject_bool_256(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_NiObject_ptr_bool* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor

// @f4 0x141b952d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NiObject_256_BSTScatterTableKernel {
struct TableEntry;
struct EntryValue;
struct BucketTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const TableEntry* endMarker;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_SetAtImpl_NiObject_256_BSTScatterTableKernel(const void* const& key, const EntryValue* value, TableEntry** inserted);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor(BucketTable* table, TableEntry* entries, uint32_t hash,
                  const void* const* key, const EntryValue* value, TableEntry** inserted);
void BSTScatterTableBase_Rehash_NiObject_BSTScatterTableHeapAllocator_256(BucketTable* table);

void BucketTable::BSTScatterTableBase_SetAtImpl_NiObject_256_BSTScatterTableKernel(const void* const& aKey, const EntryValue* aValue, TableEntry** arPreviousValue)
{
    uint32_t calculatedHash;
    BSCRC32_GenerateCRC_uint64(&calculatedHash, aKey, 0);
    const uint32_t hash = calculatedHash;
    while (!BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor(this, entries, hash, &aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_NiObject_BSTScatterTableHeapAllocator_256(this);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiObject_256_BSTScatterTableKernel

// @f4 0x141b95360  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NiObject_bool_256_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_NiObject_bool_256(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_NiObject_bool_256_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_NiObject_bool_256(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiObject_bool_256_BSTScatterTableKernel

// @f4 0x141b95470
namespace ns_DeepCopyStream_ctor {
// Base constructor of the object.
void NiStream_ctor(ConstructedObject* object);

extern const char DeepCopyStream_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* DeepCopyStream_ctor(ConstructedObject* object)
{
    NiStream_ctor(object);
    object->vtable = &DeepCopyStream_vftable;
    return object;
}
}   // namespace ns_DeepCopyStream_ctor

// @f4 0x141b954b0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiObject_operator_assign(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141b95520
namespace ns_NiPointer_NiObject_vector_deleting_dtor {
// src: PC_PDB_2019 0x14282c700

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        ((NiRefObject *)o)->DecRefCount();
    }
}

void* NiPointer_NiObject_vector_deleting_dtor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_NiObject_vector_deleting_dtor

// @f4 0x141b95610
namespace ns_DeepCopyStream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DeepCopyStream;

void NiStream_dtor(DeepCopyStream* object);  // DeepCopyStream's destructor

// src: RTTI (slot 0 of DeepCopyStream's vtable, .?AVDeepCopyStream@?A0x6f4c581a@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeepCopyStream* object, unsigned int flags)
{
    NiStream_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DeepCopyStream_scalar_deleting_dtor

// @f4 0x141b95670
namespace ns_NiObject_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class NiObject {
public:
    void* vtbl;         // +0x00

    NiObject* NiObject_scalar_deleting_dtor(int flags);
};

NiObject* NiObject::NiObject_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_NiObject_scalar_deleting_dtor

// @f4 0x141b956d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiObject_BSTScatterTableDefaultKVStorage {
struct EntryAllocator
{
    void* BSTScatterTableHeapAllocator_Allocate_NiObject_BSTScatterTableDefaultKVStorage(uint32_t count);
};
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void* EntryAllocator::BSTScatterTableHeapAllocator_Allocate_NiObject_BSTScatterTableDefaultKVStorage(uint32_t auiCount)
{
    const uint32_t entrySize = 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(auiCount) * entrySize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiObject_BSTScatterTableDefaultKVStorage

// @f4 0x141b95720  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiObject_bool {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiObject_bool(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiObject_bool

// @f4 0x141b95850  gamebryo/corelibs/nimain/NiTCollection.h:42
namespace ns_NiTNewInterface_NiPointer_NiObject_Deallocate {
struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_NiObject_Deallocate(NiRefObject** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        NiRefObject** cursor = items + count;
        while (--count >= 0) {
            NiRefObject* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(&object->m_uiRefCount);
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_NiObject_Deallocate

// @f4 0x141b95900  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_NiObject_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_NiObject_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_NiObject_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NiObject_2

// @f4 0x141b95960  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiObject {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_NiObject_ptr_NiObject_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_NiObject_ptr_NiObject_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_NiObject_ptr_NiObject_ptr *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry_NiObject_ptr_NiObject_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_NiObject(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry_NiObject_ptr_NiObject_ptr *found = 0;
    BSTScatterTableEntry_NiObject_ptr_NiObject_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_NiObject_ptr_NiObject_ptr *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiObject

// @f4 0x141b95a00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiObject_BSTScatterTableHeapAllocator_256 {
// BSTScatterTableEntry<NiObject*, NiObject*>: one slot of the hash table.
struct BSTScatterTableEntry_NiObject_ptr_NiObject_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_NiObject_ptr_NiObject_ptr* pNext;
};

// BSTScatterTableKernel for keys NiObject* and values NiObject*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_NiObject_ptr_NiObject_ptr* GetNewEntry(BSTScatterTableEntry_NiObject_ptr_NiObject_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_NiObject_ptr_NiObject_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_NiObject_ptr_NiObject_ptr* apTable)
{
    BSTScatterTableEntry_NiObject_ptr_NiObject_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiObject_BSTScatterTableHeapAllocator_256

// @f4 0x141b95a60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiObject_bool_256 {
// BSTScatterTableEntry<NiObject*, bool>: one slot of the hash table.
struct BSTScatterTableEntry_NiObject_ptr_bool {
    void* Key;
    bool Value;
    BSTScatterTableEntry_NiObject_ptr_bool* pNext;
};

// BSTScatterTableKernel for keys NiObject* and values bool: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_NiObject_ptr_bool* GetNewEntry(BSTScatterTableEntry_NiObject_ptr_bool* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_NiObject_ptr_bool* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_NiObject_ptr_bool* apTable)
{
    BSTScatterTableEntry_NiObject_ptr_bool* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiObject_bool_256

// @f4 0x141b95ac0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_NiObject_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_NiObject_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiObject_Hash

// @f4 0x141b95ba0  gamebryo/corelibs/nimain/NiObject.cpp:194
namespace ns_DeepCopyStream_LoadHeader {
extern "C" void NiTLargeArray_SetSize(void* self, uint32_t value);

struct DeepCopyStream {
    uint8_t unk00[0x318];
    uint8_t field318[0x80];
    void* m_pkIstr;
};

extern "C" bool DeepCopyStream_LoadHeader(DeepCopyStream* self)
{
    void* obj = self->m_pkIstr;
    uint32_t value;
    typedef uint64_t(__fastcall* LocalFn)(void*, uint32_t*, uint32_t);
    uint64_t result = reinterpret_cast<NiBinaryStream*>(obj)->DoRead(&value, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 8) += result;
    NiTLargeArray_SetSize(self->field318, value);
    return true;
}
}   // namespace ns_DeepCopyStream_LoadHeader

// @f4 0x141b95bf0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiObject_BSTScatterTableHeapAllocator_256 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* poldTable = allocator.entries;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(uinewsize);
    this->capacity = uinewsize;
    this->free = uinewsize;
    allocator.entries = newEntries;
    this->lastFree = uinewsize;
    if (newEntries) {
        for (uint32_t i = uinewsize; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (poldTable) {
        Entry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize) {
            --uioldsize;
            if (pentry->next) {
                this->SetAt(allocator.entries, HashPolicy()(pentry->key), pentry);
            }
            ++pentry;
        }
        allocator.Deallocate(poldTable);
    }
}

typedef BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>, BSTScatterTableHeapAllocator<TableEntry>, 0x100> TableTraits;

// src: PC_PDB_2019 0x141b95bf0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_NiObject_BSTScatterTableHeapAllocator_256

// @f4 0x141b95d00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiObject_bool_256 {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);

static inline void* HeapAlloc(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct BSTScatterTableEntry_NiObject_ptr_bool {
    uint64_t Key;
    uint64_t unk08;
    void* pNext;
};

class BSTScatterTableBase {
public:
    void Grow();

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry_NiObject_ptr_bool* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_NiObject_bool_BSTScatterTableHeapAllocator_256(BSTScatterTableBase* table, BSTScatterTableEntry_NiObject_ptr_bool* entries, uint32_t hash, BSTScatterTableEntry_NiObject_ptr_bool* entry);

void BSTScatterTableBase::Grow()
{
    uint32_t uioldsize = uiSize;
    BSTScatterTableEntry_NiObject_ptr_bool* poldTable = pTable;
    uint32_t uinewsize;
    if (uioldsize)
        uinewsize = uioldsize * 2;
    else
        uinewsize = 0x100;
    BSTScatterTableEntry_NiObject_ptr_bool* fresh = (BSTScatterTableEntry_NiObject_ptr_bool*)HeapAlloc((uint64_t)uinewsize * sizeof(BSTScatterTableEntry_NiObject_ptr_bool));
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = fresh;
    uiLastFree = uinewsize;
    if (fresh && uinewsize) {
        BSTScatterTableEntry_NiObject_ptr_bool* e = fresh;
        for (uint32_t n = uinewsize; n; --n) {
            e->pNext = 0;
            ++e;
        }
    }
    if (poldTable) {
        BSTScatterTableEntry_NiObject_ptr_bool* pentry = poldTable;
        if (uioldsize) {
            do {
                --uioldsize;
                if (pentry->pNext) {
                    uint32_t hash;
                    BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
                    BSTScatterTableKernel_SetAt_NiObject_bool_BSTScatterTableHeapAllocator_256(this, pTable, hash, pentry);
                }
                ++pentry;
            } while (uioldsize);
        }
        HeapFree(poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiObject_bool_256

// @f4 0x141b95e10  gamebryo/corelibs/nimain/NiObject.cpp:189
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t DeepCopyStream_SaveHeader(uint64_t self)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x32c);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x3a0);
    outputValue1 = value1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_28*>(value2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult1);
    return callResult1;
}

// @f4 0x141b95e70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiObject_BSTScatterTableHeapAllocator_256 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiObject_BSTScatterTableHeapAllocator_256(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NiObject_BSTScatterTableHeapAllocator_256(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_NiObject_BSTScatterTableHeapAllocator_256(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiObject_BSTScatterTableHeapAllocator_256

// @f4 0x141b95fc0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiObject_bool_BSTScatterTableHeapAllocator_256 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiObject_bool_256(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NiObject_bool_BSTScatterTableHeapAllocator_256(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_NiObject_bool_256(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiObject_bool_BSTScatterTableHeapAllocator_256

// @f4 0x141b96110  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiObject_BSTScatterTableHeapAllocator_256 {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiObject_BSTScatterTableHeapAllocator_256(BSTScatterTableBase* map);

void BSTScatterTableBase_SetAtImpl_NiObject_BSTScatterTableHeapAllocator_256(BSTScatterTableBase* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiObject_256_NoOpPreviousValueFunctor(map, map->pTable, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiObject_BSTScatterTableHeapAllocator_256(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiObject_BSTScatterTableHeapAllocator_256

// @f4 0x141b961a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiObject_bool_BSTScatterTableHeapAllocator_256 {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiObject_bool_256(BSTScatterTableBase* map);

void BSTScatterTableBase_SetAtImpl_NiObject_bool_BSTScatterTableHeapAllocator_256(BSTScatterTableBase* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiObject_bool_256_NoOpPreviousValueFunctor(map, map->pTable, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiObject_bool_256(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiObject_bool_BSTScatterTableHeapAllocator_256

// @f4 0x141b96230  gamebryo/corelibs/nimain/NiTLargeArray.inl:75
namespace ns_NiTLargeArray_SetSize {
struct NiObject {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long m_uiRefCount;
};

struct NiPointer_NiObject {
    NiObject* m_pObject;
    bool operator!=(const NiPointer_NiObject& other) const { return m_pObject != other.m_pObject; }
};

struct NiTLargeArray {
    virtual void unk00() = 0;
    NiPointer_NiObject* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

NiPointer_NiObject* NiTNewInterface_NiPointer_NiObject_Allocate(uint32_t count);
void NiTNewInterface_NiPointer_NiObject_Deallocate(NiPointer_NiObject* block);

static inline void clear_141b96230(NiPointer_NiObject* slot)
{
    NiObject* object = slot->m_pObject;
    if (object != 0) {
        slot->m_pObject = 0;
        long remaining = _InterlockedDecrement(&object->m_uiRefCount);
        if (remaining == 0)
            object->DeleteThis();
    }
}

static inline void assign_141b96230(NiPointer_NiObject* dest, const NiPointer_NiObject* src)
{
    NiObject* oldObject = dest->m_pObject;
    NiObject* newObject = src->m_pObject;
    if (oldObject != newObject) {
        if (newObject != 0)
            _InterlockedIncrement(&newObject->m_uiRefCount);
        dest->m_pObject = newObject;
        if (oldObject != 0) {
            long remaining = _InterlockedDecrement(&oldObject->m_uiRefCount);
            if (remaining == 0)
                oldObject->DeleteThis();
        }
    }
}

// src: PC_PDB_2019 0x141b96230
void NiTLargeArray_SetSize(NiTLargeArray* array, uint32_t uiMaxSize)
{
    if (uiMaxSize == array->m_uiMaxSize)
        return;

    NiPointer_NiObject zeroSlot = { 0 };

    if (uiMaxSize < array->m_uiSize) {
        for (uint32_t i = uiMaxSize; i < array->m_uiSize; ++i) {
            NiPointer_NiObject* slot = &array->m_pBase[i];
            bool occupied = (array->m_pBase[i] != zeroSlot);
            if (occupied)
                clear_141b96230(slot);
            if (occupied)
                --array->m_uiESize;
        }
        array->m_uiSize = uiMaxSize;
    }

    NiPointer_NiObject* oldBase = array->m_pBase;
    array->m_uiMaxSize = uiMaxSize;

    if (uiMaxSize != 0) {
        array->m_pBase = NiTNewInterface_NiPointer_NiObject_Allocate(uiMaxSize);
        for (uint32_t i = 0; i < array->m_uiSize; ++i)
            assign_141b96230(&array->m_pBase[i], &oldBase[i]);
        for (uint32_t i = array->m_uiSize; i < array->m_uiMaxSize; ++i)
            clear_141b96230(&array->m_pBase[i]);
    } else {
        array->m_pBase = 0;
    }

    NiTNewInterface_NiPointer_NiObject_Deallocate(oldBase);
}
}   // namespace ns_NiTLargeArray_SetSize

// @f4 0x142aee9a0  gamebryo/corelibs/nimain/NiObject.cpp:93
extern unsigned char NiObject_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, int);

void init_NiObject_ms_RTTI()
{
    NiRTTI_ctor(NiObject_ms_RTTI, "NiObject", 0);
}

// @f4 0x142aee9c0  gamebryo/corelibs/nimain/NiObject.cpp:26
extern unsigned char NiMainSDMObject[];
void NiMainSDM_ctor(void*);

void init_NiMainSDMObject()
{
    NiMainSDM_ctor(NiMainSDMObject);
}
