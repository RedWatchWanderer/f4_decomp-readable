// Functions of bsshader/BSMeshCombiner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x14283b6a0
namespace ns_BSMeshCombiner_DoCombine {
template<class T> struct ArrayIterator {
    T *p;
    ArrayIterator(T *value) : p(value) {}
    bool operator!=(const ArrayIterator &other) const { return p != other.p; }
    T &operator*() const { return *p; }
    void operator++() { ++p; }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ArrayIterator<T> begin() const { return !size ? 0 : static_cast<T *>(data); }
    ArrayIterator<T> end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};
class BSTriShape {
public:
    char object[0x158];
    unsigned char type;
};
class NiNode;
struct NodeDispatch {
    void *inherited[58];
    void (*AttachChild)(NiNode *, BSTriShape *, bool);
};
class NiNode {
public:
    NodeDispatch *dispatch;
    char sceneObject[0x100];
    unsigned __int64 flags;
    NiNode(unsigned);
};
class NiUpdateData {
public:
    float fTime;
    void *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class BSMeshCombiner {
public:
    struct ShapeEntry;
    struct DescEntry {
        unsigned __int64 uldesc;
        BSTArray<ShapeEntry> shapes[3];
        unsigned uiNumVerts;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;
    };
    BSTArray<DescEntry> entries;
    BSTArray<BSTriShape *> markers;
    bool bGenerateExtra;
    NiNode *DoCombine(const char *apDebugRefname);
private:
    BSTriShape *CombineSameFormatGPU(const DescEntry &);
    BSTriShape *CombineSameFormat(const DescEntry &);
};
extern unsigned __int64 appTimer_2, BSTimer_uiFrequency, ulTotalTime;
extern unsigned MemoryManager_Instance_uiinitFence, uiCallsRunningTotal, uiInputsRunningTotal, uiOutputsRunningTotal;
extern char MemoryManager_Instance_cbuffer[];
extern const char string_3500[], string_3501[], string_3502[];
extern __int64 BSTimer_GetHighPrecisionTime(const void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern bool BSMeshCombinerUtility_QComputeShaderEnabledS();
extern void NiAVObject_Update(NiNode *, NiUpdateData &);
extern void BSCoreMessage_DebugString(const char *, ...);
extern void BSCoreMessage_Warning_WARNING_TYPES_char(int, const char *, ...);

static inline unsigned Milliseconds() {
    return static_cast<unsigned>((BSTimer_GetHighPrecisionTime(&appTimer_2) - appTimer_2) * 1000 / BSTimer_uiFrequency);
}
// src: PC_PDB_2019 0x14283b6a0
NiNode *BSMeshCombiner::DoCombine(const char *apDebugRefname) {
    unsigned __int64 u0 = Milliseconds();
    unsigned inputCount = 0, outputCount = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NiNode *root = new (MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 16, true)) NiNode(0);
    if (entries.size) {
        for (const DescEntry &entry : entries) {
            BSTriShape *shape = BSMeshCombinerUtility_QComputeShaderEnabledS() ? CombineSameFormatGPU(entry) : CombineSameFormat(entry);
            if (shape) {
                if (shape->type == 5)
                    root->flags |= 0x1000;
                root->dispatch->AttachChild(root, shape, true);
                for (const auto &group : entry.shapes)
                    inputCount += group.size;
                ++outputCount;
            }
        }
        for (BSTriShape *marker : markers)
            root->dispatch->AttachChild(root, marker, true);
        NiUpdateData update;
        NiAVObject_Update(root, update);
        ++uiCallsRunningTotal;
        uiInputsRunningTotal += inputCount;
        uiOutputsRunningTotal += outputCount;
        BSCoreMessage_DebugString(string_3500, apDebugRefname ? apDebugRefname : "unnamed object", inputCount, outputCount, markers.size, uiInputsRunningTotal, uiOutputsRunningTotal, uiCallsRunningTotal);
    } else {
        BSCoreMessage_Warning_WARNING_TYPES_char(11, string_3501, apDebugRefname);
    }
    unsigned __int64 elapsed = static_cast<unsigned __int64>(Milliseconds()) - u0;
    ulTotalTime += elapsed;
    BSCoreMessage_DebugString(string_3502, apDebugRefname, static_cast<unsigned>(elapsed), static_cast<unsigned>(ulTotalTime));
    return root;
}
}   // namespace ns_BSMeshCombiner_DoCombine

// @f4 0x142840d60
namespace ns_BSTArray_ConstructDefaultItems_BSMeshCombiner {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator&);
extern void BSTArrayBase_ctor(BSTArrayBase&);
template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(allocator);
        BSTArrayBase_ctor(elements);
    }
    ~BSTArray();
private:
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

class BSMeshCombiner {
public:
    struct ShapeEntry;
    struct DescEntry {
        unsigned __int64 uldesc;
        BSTArray<ShapeEntry, BSTArrayHeapAllocator> shapes[3];
        unsigned uiNumVerts;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;

        DescEntry() : uldesc(0), uiNumVerts(0), bHasExtraLeafAnimData(false) {
            fExtraLeafAnimData[0] = fExtraLeafAnimData[1] = 0.0f;
        }
    };
};

template<>
// src: PC_PDB_2019 0x142840d60
void BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSMeshCombiner::DescEntry* next = static_cast<BSMeshCombiner::DescEntry*>(allocator.data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSMeshCombiner::DescEntry;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSMeshCombiner

// @f4 0x142b4bec0
namespace ns_init_bMeshCombinerMaterialComparison {
// src: PC_PDB_2019 0x142b4bec0: bMeshCombinerMaterialComparison. One definition, two functions: its dynamic initializer 0x142b4bec0 and its atexit
// destructor 0x142c094f0.
SettingT<INISettingCollection> bMeshCombinerMaterialComparison("bMeshCombinerMaterialComparison:Display", false);
}   // namespace ns_init_bMeshCombinerMaterialComparison

// @f4 0x142c094f0
namespace ns_atexit_bMeshCombinerMaterialComparison {
// src: PC_PDB_2019 0x142b4bec0: bMeshCombinerMaterialComparison. One definition, two functions: its dynamic initializer 0x142b4bec0 and its atexit
// destructor 0x142c094f0.
SettingT<INISettingCollection> bMeshCombinerMaterialComparison("bMeshCombinerMaterialComparison:Display", false);
}   // namespace ns_atexit_bMeshCombinerMaterialComparison
