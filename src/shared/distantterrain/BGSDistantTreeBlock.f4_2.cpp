// Functions of shared/distantterrain/BGSDistantTreeBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1407afe80
namespace ns_BGSDistantTreeBlock_ClearTrees {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned remaining = _InterlockedDecrement(&m_uiRefCount);
        if (remaining == 0)
            DeleteThis();
    }
};

class NiAVObject : public NiRefObject {
public:
    virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D(); virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C(); virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F(); virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void SetAppCulled(bool abAppCulled);
};

class NiNode : public NiRefObject {
public:
    virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D(); virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C();
    virtual void DetachChild(NiAVObject* apChild);
};
extern NiNode* BGSTerrainManager_spTreeNode;

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            T* old = m_pObject;
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
};

extern void BSTScatterTableKernel_NoOpFunctor_InstanceData(void* apKey, void* apValue);

template <class K, class V> struct BSTHashMap {
    struct Entry {
        K key;
        V value;
        Entry* next;
    };
    unsigned __int64 pad00;
    unsigned pad08, capacity, free, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    void Clear() {
        if (entries) {
            Entry* e = entries;
            unsigned n = capacity;
            while (n) {
                --n;
                if (e->next) {
                    BSTScatterTableKernel_NoOpFunctor_InstanceData(&e->key, &e->value);
                    e->next = 0;
                }
                ++e;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        lastFree = capacity;
    }
};

class BGSTerrainNode;

class BGSDistantTreeBlock {
public:
    struct InstanceData;
    struct TreeGroup {
        NiPointer<NiAVObject> spGeometry;
        BSTArray<void*> Instances;

        static void operator delete(void* block) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        }
    };

    BSTArray<TreeGroup*> TreeGroups;
    BSTHashMap<unsigned, InstanceData*> InstanceMap;
    BSTHashMap<unsigned, TreeGroup*> NextGroup;
    BGSTerrainNode* pNode;
    bool bDoneLoading;
    bool bAttached;
    bool bAllVisible;

    void ClearTrees();
};

// src: PC_PDB_2019 0x1407afe80
void BGSDistantTreeBlock::ClearTrees() {
    MemoryContext context(0x53);
    for (unsigned i = 0; i < TreeGroups.size; ++i) {
        if (TreeGroups[i]->spGeometry)
            TreeGroups[i]->spGeometry->SetAppCulled(false);
        TreeGroups[i]->Instances.Clear();
        if (BGSTerrainManager_spTreeNode && TreeGroups[i]->spGeometry) {
            BGSTerrainManager_spTreeNode->DetachChild(TreeGroups[i]->spGeometry);
            TreeGroups[i]->spGeometry = 0;
        }
        delete TreeGroups[i];
    }
    TreeGroups.Clear();
    InstanceMap.Clear();
}
}   // namespace ns_BGSDistantTreeBlock_ClearTrees
