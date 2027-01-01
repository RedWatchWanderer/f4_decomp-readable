#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// src: PC_PDB_2019 BSFixedString::QString and BSFixedString::~BSFixedString
const char* BSFixedString_QString(const BSFixedString* string);
void BSFixedString_dtor(BSFixedString* string);

// src: reasoned comparison for the tree's string-address order
struct InternedKeyAddress {
    const char* address;

    explicit InternedKeyAddress(const BSFixedString& string) : address(BSFixedString_QString(&string)) {}

    bool operator>=(const InternedKeyAddress& other) const
    {
        return other.address <= address;
    }
};

// src: PC_PDB_2019
template <class Key>
class BSTScrapSet {
public:
    struct Entry {
        Key key; // src: reasoned name for the set entry's stored key
    };
};


// src: PC_PDB_2019
template <class Key, class Value, class Entry, class Allocator, unsigned int PageSize,
          unsigned int Flags>
class BSTBTreePolicy : private Allocator {
    struct Node {
        Entry Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

public:
    struct NoOpFunctor {};

private:
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    static void ShiftLeft(Node*, unsigned int, unsigned int);
    void RemoveEntryFromNonLeaf(Node*, Node*, unsigned int&, unsigned int);
    void HandleUnderflow(Node*, Node*, unsigned int&, unsigned int);

    template <class Functor>
    bool RemoveEntry(Node*, unsigned int&, const Key&, Functor&);
};

// src: PC_PDB_2019 0x1427a3230
template <class Key, class Value, class Entry, class Allocator, unsigned int PageSize,
          unsigned int Flags>
template <class Functor>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, PageSize, Flags>::RemoveEntry(
    Node* apNode, unsigned int& aruiHeightModified, const Key& arKey, Functor& arFunctor)
{
    unsigned int uiused = apNode->uiUsedEntries;
    unsigned int uileft = 0;
    unsigned int uiright = uiused;
    if (uiright != 0) {
        do {
            unsigned int uiindex = (uileft + uiright) / 2;
            if (InternedKeyAddress(apNode->Entries[uiindex].key) >= InternedKeyAddress(arKey)) {
                uiright = uiindex;
            } else {
                uileft = uiindex + 1;
            }
        } while (uileft < uiright);
    }

    Node* pnextNode = apNode->pNodes[uiright];
    if (uiright < uiused && apNode->Entries[uiright].key.pData == arKey.pData) {
        BSFixedString_dtor(&apNode->Entries[uiright].key);
        if (!pnextNode) {
            --uiused;
            ShiftLeft(apNode, uiright, uiused);
            apNode->uiUsedEntries = uiused;
            aruiHeightModified = uiused < 3;
            return true;
        }

        RemoveEntryFromNonLeaf(apNode, pnextNode, aruiHeightModified, uiright);
        if (aruiHeightModified) {
            HandleUnderflow(apNode, pnextNode, aruiHeightModified, uiright);
        }
        return true;
    }

    if (pnextNode) {
        bool removed = RemoveEntry(pnextNode, aruiHeightModified, arKey, arFunctor);
        if (aruiHeightModified) {
            HandleUnderflow(apNode, pnextNode, aruiHeightModified, uiright);
        }
        return removed;
    }

    return false;
}

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> ScrapStringTree;

template bool ScrapStringTree::RemoveEntry<ScrapStringTree::NoOpFunctor>(
    ScrapStringTree::Node*, unsigned int&, const BSFixedString&, ScrapStringTree::NoOpFunctor&);
