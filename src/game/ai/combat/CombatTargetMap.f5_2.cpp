// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x141095b40
namespace ns_CombatTargetMap_GetUnreservedAngle {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const K& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey, 0);
        return uiCRC;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue,
                            const typename Traits::key_type& akKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const typename Traits::key_type& akKey, typename Traits::value_type& arValue) const
    {
        const entry_type* pEntry = this->GetAt(pTable, this->Hash(akKey), akKey);
        if (!pEntry)
            return false;
        arValue = pEntry->value;
        return true;
    }

public:
    entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef typename Table<K, V>::type table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    bool GetAt(const typename Traits::key_type& akKey, typename Traits::value_type& arValue) const
    {
        return this->GetAtImpl(akKey, arValue);
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table> >
{
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;     // name is a guess
    volatile unsigned int uiLockCount;   // name is a guess
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}
    uint32_t uiHandle; // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class Actor;
extern const float DEG_360_CombatTargetMap; // DEG_360
extern "C" float fmodf(float, float);

class CombatTargetLocationAngle
{
public:
    CombatTargetLocationAngle(float angle, float width)
    {
        const float fullCircle = DEG_360_CombatTargetMap;
        fAngle = angle;
        fWidth = width;
        const float halfWidth = width * 0.5f;
        float start = fmodf(angle - halfWidth, fullCircle);
        if (start < 0.0f)
            start += fullCircle;
        fStart = start;
        float end = fmodf(angle + halfWidth, fullCircle);
        if (end < 0.0f)
            end += fullCircle;
        fEnd = end;
    }

    float fAngle, fWidth, fStart, fEnd;
};

class CombatTargetReservation
{
public:
    bool GetUnreservedAngle(BSPointerHandle<Actor> ahActor, float afAngle, CombatTargetLocationAngle& arAngle) const;
};

class CombatTargetMap : public BSTSingletonSDM<CombatTargetMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool GetUnreservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor, float afAngle,
                            CombatTargetLocationAngle& arAngle) const;

    BSTHashMap<unsigned int, CombatTargetReservation*, BSTDefaultScatterTable> ReservationMap;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141095b40
bool CombatTargetMap::GetUnreservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor,
                                         float afAngle, CombatTargetLocationAngle& arAngle) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(Lock);
    bool available = true;
    CombatTargetReservation* reservation;
    if (ReservationMap.GetAt(auiTargetID, reservation) && reservation)
        available = reservation->GetUnreservedAngle(ahActor, afAngle, arAngle);
    else
        arAngle = CombatTargetLocationAngle(afAngle, DEG_360_CombatTargetMap);
    return available;
}
}   // namespace ns_CombatTargetMap_GetUnreservedAngle
