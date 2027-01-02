// BSTBTree.h: BSTBTree, a map that is a B-tree with pages of PageSize bytes
// src: PC_PDB_2019 (the type records: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTTuple.h"
#include "BSTHashMap.h"

template<class K, class V, class EntryType, class Alloc, int PageSize, int Unused> class BSTBTreePolicy : protected Alloc
{
public:
    static const int MaxEntriesC = (PageSize - 2 * sizeof(void*)) / (sizeof(EntryType) + sizeof(void*));

    // a page: its entries are sorted by their keys, and between them are the pages with the keys that lie between
    struct Node
    {
        Node* QLeftEntryNode(unsigned int auiEntry) const { return pNodes[auiEntry]; }

        EntryType Entries[MaxEntriesC];
        Node* pNodes[MaxEntriesC + 1];
        unsigned int uiUsedEntries;
    };

    struct ExtractValueFunctor
    {
        ExtractValueFunctor(V& arValueStore) : rValueStore(arValueStore) {}
        void operator()(const V& arValue) const { rValueStore = arValue; }

        V& rValueStore;
    };
    struct ConstIterator { Node* pNode; unsigned int uiEntry; };
    struct Iterator : public ConstIterator {};

    BSTBTreePolicy();
    ~BSTBTreePolicy();
    bool SetAtImpl(const K& arKey, const V& arValue);
    bool GetAtImpl(const K& arKey, V& arValue) const { return SearchAtRoot(arKey, ExtractValueFunctor(arValue)); }
    void ClearImpl(bool abFreeMemory);

    template<class FunctorType> bool SearchAtRoot(const K& arKey, const FunctorType& arFunctor) const { return pRoot ? Search(pRoot, arKey, arFunctor) : false; }
    // calls the functor with the value of the key if the key is in the page or below it
    template<class FunctorType> static bool Search(const Node* apNode, const K& arKey, const FunctorType& arFunctor)
    {
        const Node* pnode = apNode;
        do
        {
            const unsigned int uiused = pnode->uiUsedEntries;
            unsigned int uileft = 0;
            unsigned int uiright = uiused;
            while (uileft < uiright)
            {
                const unsigned int uiindex = (uiright + uileft) / 2;
                if (arKey <= pnode->Entries[uiindex].QKey())
                    uiright = uiindex;
                else
                    uileft = uiindex + 1;
            }
            if (uiright < uiused && pnode->Entries[uiright].QKey() == arKey)
            {
                arFunctor(pnode->Entries[uiright].QValue());
                return true;
            }
            pnode = pnode->QLeftEntryNode(uiright);
        } while (pnode);
        return false;
    }

    // calls the functor with every key and value, in the order of the keys, as long as it answers Continue
    template<class FunctorType> void ForEachImpl(const FunctorType& arFunctor) const
    {
        if (pRoot)
            IterateNode(pRoot, arFunctor);
    }
    template<class FunctorType> static BSContainer::ForEachResult IterateNode(const Node* apNode, const FunctorType& arFunctor);

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

template<class K, class V, class EntryType, class Alloc, int PageSize, int Unused> class BSTBTree
    : public BSTHashMapBase<BSTHashMapTraits<K, V, BSTBTreePolicy<K, V, EntryType, Alloc, PageSize, Unused> > >
{
public:
    BSTBTree() {}
    ~BSTBTree() {}
};
