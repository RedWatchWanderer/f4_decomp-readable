// Functions of shared/pathfinding/obstacle/NavMeshObstacleCoverManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1402868e0
namespace ns_NavMeshObstacleCoverManager_ctor {
class TESForm
{
public:
	TESForm();
	virtual ~TESForm();
	virtual void SetFormID(unsigned int auiID, bool abUpdateFile);

	unsigned char pad08[0x1a - 8];
	unsigned char cFormType;
	unsigned char pad1b[0x20 - 0x1b];
};

template <class T>
class BSTSingletonImplicit
{
};

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

class BSNavmeshObstacleCoverDataArray;

// The shared end-of-chain sentinel for scatter tables (no symbol yet).
extern const void* const BSTScatterTableKernel_deadbeef_56;

// Layout of BSTHashMap<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable>.
class ObstacleCoverMap
{
public:
	ObstacleCoverMap() :
		uiSize(0),
		uiFree(0),
		uiLastFree(0),
		pSentinel(&BSTScatterTableKernel_deadbeef_56),
		pTable(0)
	{
	}

	unsigned __int64 pad00;
	unsigned int pad08;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	const void* pSentinel;
	unsigned __int64 pad20;
	void* pTable;
};

class NavMeshObstacleCoverManager : public TESForm, public BSTSingletonImplicit<NavMeshObstacleCoverManager>
{
public:
	NavMeshObstacleCoverManager();

	ObstacleCoverMap ObstacleCoverMap;
};

// src: PC_PDB_2019 0x1402868e0
NavMeshObstacleCoverManager::NavMeshObstacleCoverManager()
{
	cFormType = 0x9a;
	SetFormID(0x26, true);
}
}   // namespace ns_NavMeshObstacleCoverManager_ctor

// @f4 0x1402881a0
namespace ns_BSTScatterTableKernel_ConstructEntry_NavMeshObstacleCoverManager {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

struct CountedObject {
    uint8_t unk00[0x18];
    volatile long refCount;
};

struct CountedPtr {
    CountedPtr(const CountedPtr& other) : object(other.object) {
        CountedObject* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }

    CountedObject* object;
};

struct NamedBinding {
    NamedBinding(const BSFixedString& name, const CountedPtr& target, void* value) : name(name), target(target), value(value) {}

    BSFixedString name;
    CountedPtr target;
    void* value;
};

// Constructs a binding in place.
void BSTScatterTableKernel_ConstructEntry_NavMeshObstacleCoverManager(NamedBinding* where, void* value, const BSFixedString& name, const CountedPtr& target) {
    if (where) {
        new (where) NamedBinding(name, target, value);
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_NavMeshObstacleCoverManager
