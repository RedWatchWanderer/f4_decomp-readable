#include "shared/umbra_types.h"
#include <new>

namespace Umbra {
// The data of a tome as it stands in the file.
class ImpTome
{
public:
    const AABB& getAABB() const { return m_aabb; }    // name guessed

private:
    unsigned char unk00[0x14];
    AABB m_aabb;    // 0x14, name guessed
};

// Makes one tome out of several.
class RuntimeTomeGenerator
{
public:
    struct Result
    {
        Result();
        ~Result();
        void clear(bool ownsTome);    // name of the parameter guessed

        Allocator* m_allocator;    // 0x00, names guessed
        const ImpTome* m_tome;     // 0x08
        unsigned int unk10;
        unsigned int unk14;
        int unk18;
    };

    RuntimeTomeGenerator(Allocator* allocator, Allocator* resultAllocator, unsigned int flags, const ImpTome** tomes, int numTomes, const AABB& aabb);
    ~RuntimeTomeGenerator();

    TomeCollection::ErrorCode buildTome(Result& result, const Result* previous, size_t size);

private:
    unsigned char unk000[0x270];
};

class ImpTomeCollection : public Allocator
{
public:
    TomeCollection::ErrorCode build(const ImpTome** tomes, int numTomes, const AABB& aabb, Allocator* allocator, const ImpTomeCollection* previous);

private:
    void clear()
    {
        m_result.clear(m_ownsResult);
        m_ownsResult = false;
    }

    // The names of the members are guessed.
    Allocator* m_allocator;                   // 0x08
    SingleBlockAllocator m_blockAllocator;    // 0x10
    bool m_ownsResult;                        // 0x30
    RuntimeTomeGenerator::Result m_result;    // 0x38
};

// Makes the tome that the queries use. A single tome that covers the box is used as it is.
// allocator: for the work, otherwise the allocator of the collection.
// previous: an earlier result, parts of which can be used again.
// src: PC_PDB_2019 0x1428f6200
TomeCollection::ErrorCode ImpTomeCollection::build(
    const ImpTome** tomes, int numTomes, const AABB& aabb, Allocator* allocator, const ImpTomeCollection* previous)
{
    RuntimeTomeGenerator* generator = NULL;
    UserCallbackAllocator userAllocator(allocator);
    if (!allocator)
    {
        if (!m_allocator)
            return TomeCollection::ERROR_INVALID_PARAM;
        allocator = this;
    }
    else
    {
        allocator = &userAllocator;
    }

    try
    {
        clear();
        if (numTomes <= 0)
            return TomeCollection::SUCCESS;
        if (numTomes == 1)
        {
            if (!tomes[0])
                return TomeCollection::ERROR_INVALID_PARAM;
            const Tome::Status status = reinterpret_cast<const Tome*>(tomes[0])->getStatus();
            if (status == Tome::STATUS_CORRUPT)
                return TomeCollection::ERROR_CORRUPT_TOME;
            if (status != Tome::STATUS_OK)
                return TomeCollection::ERROR_INVALID_PARAM;
            const AABB tomeBounds = tomes[0]->getAABB();
            // A box that is not in order stands for no limit.
            if (!(aabb.getMin().x <= aabb.getMax().x && aabb.getMin().y <= aabb.getMax().y && aabb.getMin().z <= aabb.getMax().z) ||
                tomeBounds.contains(aabb))
            {
                m_result.m_tome = tomes[0];
                return TomeCollection::SUCCESS;
            }
        }

        const RuntimeTomeGenerator::Result* previousResult = NULL;
        if (previous && previous->m_result.m_tome && previous->m_ownsResult)
            previousResult = &previous->m_result;
        m_ownsResult = true;
        Allocator* resultAllocator = this;
        if (m_blockAllocator.getBlockSize())
        {
            resultAllocator = &m_blockAllocator;
            // The new result must not overwrite the one it is made from.
            if (previous && previous->m_blockAllocator.getBlock() == m_blockAllocator.getBlock())
                return TomeCollection::ERROR_INVALID_PARAM;
        }

        void* memory = allocator->allocate(sizeof(RuntimeTomeGenerator), NULL);
        generator = memory ? new (memory) RuntimeTomeGenerator(allocator, resultAllocator, 0, tomes, numTomes, aabb) : NULL;
        if (!generator)
            return TomeCollection::ERROR_OUT_OF_MEMORY;
        const TomeCollection::ErrorCode error = generator->buildTome(m_result, previousResult, m_blockAllocator.getBlockSize());
        generator->~RuntimeTomeGenerator();
        allocator->deallocate(generator);
        return error;
    }
    catch (OutOfMemoryException)
    {
        if (generator)
        {
            generator->~RuntimeTomeGenerator();
            allocator->deallocate(generator);
        }
        return TomeCollection::ERROR_OUT_OF_MEMORY;
    }
}
}
