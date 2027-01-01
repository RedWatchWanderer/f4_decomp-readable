// BSTHashMap.h: the engine's hash map, one definition for all its key and value types (in the original: bscore/bsthashmap.h
// and .inl). The map only passes its calls on to its table, the ...Impl members of BSTScatterTable.h.
//
// A member function of the game is one line, for example
//   template bool BSTHashMap<unsigned int, BGSKeyword*>::MapBase::Remove(const unsigned int&);
// Names and parameters are those of the original type records (1.10.155). MapBase is this project's short name for the
// base class with its full argument list, and so is the default of BSTHashMap's last argument, which the records always spell out.
#pragma once
#include "BSTScatterTable.h"

template<class K, class V, class ScatterTable> struct BSTHashMapTraits
{
    typedef K KeyType;
    typedef V ValueType;
    typedef ScatterTable TableType;
};

template<class Traits> class BSTHashMapBase : public Traits, private Traits::TableType
{
public:
    typedef BSTHashMapBase<Traits> MapBase;
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::TableType TableType;
    typedef typename TableType::ConstIterator ConstIterator;
    typedef typename TableType::Iterator Iterator;

    // Adds every key and value it is called with to another map.
    template<class TargetTraits> struct CopyKV
    {
        CopyKV(BSTHashMapBase<TargetTraits>* apTarget) : pTarget(apTarget) {}
        BSContainer::ForEachResult operator()(const KeyType& aKey, const ValueType& aValue) const
        {
            pTarget->SetAt(aKey, aValue);
            return BSContainer::Continue;
        }

        BSTHashMapBase<TargetTraits>* pTarget;
    };

    BSTHashMapBase() {}
    BSTHashMapBase(unsigned int auiBaseSize) : TableType(auiBaseSize) {}
    BSTHashMapBase(const BSTHashMapBase& arSource) { arSource.CopyTo(*this); }
    ~BSTHashMapBase() {}

    void Reserve(unsigned int auiSize) { this->ReserveImpl(auiSize); }
    bool SetAt(const KeyType& aKey, const ValueType& aValue, ValueType& aPreviousValue) { return this->SetAtImpl(aKey, aValue, aPreviousValue); }
    bool SetAt(const KeyType& aKey, const ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
    bool SetAtIfNotPresent(const KeyType& aKey, const ValueType& aValue, ValueType& aPreviousValue) { return this->SetAtIfNotPresentImpl(aKey, aValue, aPreviousValue); }
    bool SetAtIfNotPresent(const KeyType& aKey, const ValueType& aValue) { return this->SetAtIfNotPresentImpl(aKey, aValue); }
    void GetAt(const ConstIterator& aWhere, KeyType& aKey, ValueType& aValue) const { this->GetAtImpl(aWhere, aKey, aValue); }
    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool QContainsKey(const KeyType& aKey) const { return this->QContainsKeyImpl(aKey); }
    Iterator RemoveAt(const Iterator& aWhere) { return this->RemoveAtImpl(aWhere); }
    bool RemoveAt(const KeyType& aKey, ValueType& aValue) { return this->RemoveAtImpl(aKey, aValue); }
    bool Remove(const KeyType& aKey) { return this->RemoveImpl(aKey); }
    template<class Functor> bool ConditionalRemoveAt(const KeyType& aKey, Functor& arFunctor) { return this->ConditionalRemoveAtImpl(aKey, arFunctor); }
    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
    template<class Functor> void ClearEach(Functor& arFunctor, bool abFreeMemory) { this->ClearEachImpl(arFunctor, abFreeMemory); }
    unsigned int QSize() const { return this->QSizeImpl(); }
    Iterator Begin() { return this->BeginImpl(); }
    ConstIterator Begin() const { return this->BeginImpl(); }
    Iterator begin() { return this->BeginImpl(); }
    ConstIterator begin() const { return this->BeginImpl(); }
    Iterator End() { return this->EndImpl(); }
    ConstIterator End() const { return this->EndImpl(); }
    Iterator end() { return this->EndImpl(); }
    ConstIterator end() const { return this->EndImpl(); }
    void GetValue(const ConstIterator& aWhere, ValueType& aValue) const { this->GetValueImpl(aWhere, aValue); }
    template<class Functor> void ForEach(Functor& arFunctor) const { this->ForEachImpl(arFunctor); }
    template<class Functor> void ForEach(const Functor& arFunctor) const { this->ForEachImpl(arFunctor); }

    template<class TargetTraits> void CopyTo(BSTHashMapBase<TargetTraits>& arRhs) const
    {
        if (this != &arRhs)
        {
            arRhs.Clear(false);
            ForEach(CopyKV<TargetTraits>(&arRhs));
        }
    }
};

template<class K, class V, template<class, class> class ScatterTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, ScatterTable<K, V> > >
{
public:
    BSTHashMap() {}
    BSTHashMap(unsigned int auiBaseSize) : BSTHashMap::MapBase(auiBaseSize) {}
    BSTHashMap(const BSTHashMap& arSource) : BSTHashMap::MapBase(arSource) {}
    ~BSTHashMap() {}
};
