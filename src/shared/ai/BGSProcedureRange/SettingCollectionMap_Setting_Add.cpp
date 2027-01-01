#include "BSFixedString.h"
#include "Setting.h"
#include <new>
#include "shared/BSTObjectArenaHeapAlloc.h"

extern BSFixedString *BSFixedString_ctor(BSFixedString *);
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *);
extern BSFixedString *BSFixedString_ctor_2(BSFixedString *, const BSFixedString &);
extern void BSFixedString_dtor(BSFixedString *);
extern const char *BSFixedString_QString(const BSFixedString *);
class SettingKey : public BSFixedString {
  public:
    SettingKey() { BSFixedString_ctor(this); }
    explicit SettingKey(const char *text) { BSFixedString_ctor_char(this, text); }
    SettingKey(const SettingKey &key) { BSFixedString_ctor_2(this, key); }
    ~SettingKey() { BSFixedString_dtor(this); }
    const char *QString() const { return BSFixedString_QString(this); }
};

struct SettingMapEntry {
    SettingKey K;
    Setting *pV;
    SettingMapEntry() : pV(0) {}
};


class SettingTree : public BSTObjectArenaHeapAlloc {
  public:
    struct Node {
        SettingMapEntry Entries[4];
        Node *pNodes[5];
        unsigned uiUsedEntries;
    };
    struct EntryAccum {
        SettingMapEntry Entry;
        Node *pNode;
        EntryAccum() : pNode(0) {}
    };
    struct NoOpFunctor {};
    struct PreviousValueInvokedDetect {
        NoOpFunctor &rHandler;
        unsigned uiUniqueKey;
        PreviousValueInvokedDetect(NoOpFunctor &f) : rHandler(f), uiUniqueKey(1) {}
    };
    unsigned uiActiveEntry;
    unsigned uiAllocatedSize;
    Node *pRoot;
    Node *pAvailNodes;
};
extern bool BSTBTreePolicy_InsertEntry_BGSProcedureRange(SettingTree *, SettingTree::Node *, unsigned &, SettingTree::EntryAccum &,
                          const BSFixedString &, Setting *const &, SettingTree::PreviousValueInvokedDetect &,
                          bool);

struct SettingTreeStorage {
    void *vtable;
    SettingTree policy;
};
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};

template <>
// src: PC_PDB_2019 0x140021ea0
void SettingCollectionMap<Setting>::Add(Setting *apSetting) {
    MemoryContext context(99);
    if (apSetting && apSetting->pKey) {
        SettingKey key(apSetting->pKey);
        SettingTree &tree = reinterpret_cast<SettingTreeStorage *>(Settings)->policy;
        SettingTree::Node *node = tree.pRoot;
        while (node) {
            unsigned low = 0;
            unsigned count = node->uiUsedEntries;
            unsigned high = count;
            while (low < high) {
                unsigned mid = (low + high) >> 1;
                const char *search = key.QString();
                if (search <= node->Entries[mid].K.QString())
                    high = mid;
                else
                    low = mid + 1;
            }
            if (high < count && node->Entries[high].K.pData == key.pData)
                break;
            node = node->pNodes[high];
        }
        if (!node) {
            SettingTree::NoOpFunctor previous;
            if (!tree.pRoot) {
                SettingTree::Node *node = tree.pAvailNodes;
                if (node)
                    tree.pAvailNodes = node->pNodes[0];
                else {
                    node = static_cast<SettingTree::Node *>(tree.Allocate(128));
                    tree.uiAllocatedSize += 4;
                }
                node->pNodes[0] = 0;
                node->uiUsedEntries = 0;
                tree.pRoot = node;
                tree.pRoot->pNodes[0] = 0;
            }
            SettingTree::EntryAccum accum;
            SettingTree::Node *oldRoot = tree.pRoot;
            unsigned heightModified = 0;
            SettingTree::PreviousValueInvokedDetect detector(previous);
            BSTBTreePolicy_InsertEntry_BGSProcedureRange(&tree, oldRoot, heightModified, accum, key, apSetting, detector, false);
            if (heightModified) {
                SettingTree::Node *node = tree.pAvailNodes;
                if (node)
                    tree.pAvailNodes = node->pNodes[0];
                else {
                    node = static_cast<SettingTree::Node *>(tree.Allocate(128));
                    tree.uiAllocatedSize += 4;
                }
                node->pNodes[0] = 0;
                node->uiUsedEntries = 0;

                ++node->uiUsedEntries;
                node->pNodes[0] = oldRoot;
                new (node->Entries) SettingMapEntry(accum.Entry);
                node->pNodes[1] = accum.pNode;
                tree.pRoot = node;
            }
            tree.uiActiveEntry += detector.uiUniqueKey;
        }
    }
}
