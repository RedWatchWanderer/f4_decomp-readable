// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1416b6800
namespace ns_hknpStreamContactSolver_buildJacobian {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Target
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint16_t unknown030;
};

struct Source
{
    uint8_t unknown000[0xa8];
    Target* unknown0a8;
};

uint16_t StreamContactSolver_buildContact(void* object, Source* source, void* context, void* data, uint64_t first, uint64_t second, uint64_t third, Object* entry);

void hknpStreamContactSolver_buildJacobian(void* object, Source* source, void* context, void* data, uint64_t first, uint64_t second, uint64_t third, Object* entry)
{
    uint16_t result = StreamContactSolver_buildContact(object, source, context, data, first, second, third, entry);
    Target* target = source->unknown0a8;
    uint64_t value = entry->unknown008;
    target->unknown030 = static_cast<uint16_t>(result - static_cast<uint16_t>(value));
    target->unknown028 = value;
}
}   // namespace ns_hknpStreamContactSolver_buildJacobian

// @f4 0x1416b6870
namespace ns_hknpStreamContactSolver_buildJacobianV {
extern void hknpStreamContactSolver_buildJacobian(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpStreamContactSolver_buildJacobianV(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)
{
  uint8_t buffer48 [64];

  buffer48[0] = 0;
  hknpStreamContactSolver_buildJacobian((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(buffer48), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7), (uint64_t)(argument8));
  return;
}
}   // namespace ns_hknpStreamContactSolver_buildJacobianV

// @f4 0x1416b68e0
namespace ns_hknpStreamContactSolver_cloneJacobianIntoStream {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpStreamContactJacobian;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
class hknpCsContactJacWriter;

namespace hkBlockStreamBase
{
    struct Block;
}

struct JacobianData
{
    uint8_t unknown000[2];
    uint8_t unknown002;
    uint8_t unknown003;
    uint8_t unknown004;
};

hknpStreamContactJacobian* hknpStreamContactSolver_copyJacobianIntoStream(void const*, hknpManifoldCollisionCache*, int, unsigned char, unsigned char, hknpCsUint8Reader*, hknpCsContactJacWriter*, hkBlockStreamBase::Block**);

hknpStreamContactJacobian* hknpStreamContactSolver_cloneJacobianIntoStream(
    void const* source,
    hknpManifoldCollisionCache* cache,
    hknpCsUint8Reader* reader,
    hknpCsContactJacWriter* writer,
    hkBlockStreamBase::Block** block)
{
    return hknpStreamContactSolver_copyJacobianIntoStream(
        source, cache,
        static_cast<JacobianData const*>(source)->unknown002,
        static_cast<JacobianData const*>(source)->unknown003,
        static_cast<JacobianData const*>(source)->unknown004,
        reader, writer, block);
}
}   // namespace ns_hknpStreamContactSolver_cloneJacobianIntoStream

// @f4 0x1416b9290
namespace ns_hknpStreamContactSolver_allocateTemps {
// src: PC_PDB_2019 0x1416b9290

namespace hkBlockStreamBase {
    class Stream {
    public:
        uint64_t unk00;
        int32_t m_numTotalElements;
    };

    class Block;

    class Writer {
    public:
        void batchReserveAndAdvance(int32_t numElements, int32_t elementSize);

        Stream* m_blockStream;
        Block* m_currentBlock;
        int32_t m_currentByteLocation;
        int32_t m_currentBlockNum;
        uint64_t unk18;
        uint64_t unk20;
    };

    class Range {
    public:
        void setEndPoint(const Writer* __restrict writer);
        void setStartPoint(const Writer* __restrict writer) {
            Block* blk = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockIdx = static_cast<uint16_t>(writer->m_currentBlockNum);
            int32_t num = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNum);
            m_startBlock = blk;
            m_startByteLocation = byteLoc;
            m_startBlockIndex = blockIdx;
            m_numElements = num;
        }

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockIndex;
        int32_t m_numElements;
    };

    class LinkedRange : public Range {
    public:
        LinkedRange* m_next;
        uint64_t unk18;
    };
}

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    uint8_t m_solverId;
    uint8_t pad21;
    uint16_t pad22;
    uint32_t pad24;
    uint64_t pad28;
};

class hknpCsContactJacRange : public hknpCsJacRange {
public:
    hkBlockStreamBase::Range m_tempRange;
    int32_t m_numTempBytes;
    int32_t m_maxElemSize;
};

namespace StreamContactSolver {
    inline void allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer) {
        int32_t elemSize = jacRange->m_maxElemSize * 4 + 4;
        int32_t totalSize = jacRange->m_numTempBytes + writer->m_currentByteLocation;
        int32_t extra = 0;
        int32_t numBlocks = totalSize / 4064;
        while (numBlocks > 0) {
            totalSize += numBlocks * (elemSize - 4064);
            extra += numBlocks * elemSize;
            numBlocks = totalSize / 4064;
        }
        jacRange->m_tempRange.setStartPoint(writer);
        writer->batchReserveAndAdvance((jacRange->m_numTempBytes + extra) / 4, 4);
        jacRange->m_tempRange.setEndPoint(writer);
    }
}

class hknpStreamContactSolverBase {
public:
    virtual ~hknpStreamContactSolverBase();
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);

    uint64_t unk08;
};

class hknpStreamContactSolver : public hknpStreamContactSolverBase {
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);
};

hknpCsJacRange* hknpStreamContactSolver::allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers) {
    hknpCsUint8Writer* writer = writers[0];
    uint8_t solverId = jacRange->m_solverId;
    do {
        if (&StreamContactSolver::allocateTemps) {
            StreamContactSolver::allocateTemps(static_cast<hknpCsContactJacRange*>(jacRange), writer);
        }
        jacRange = static_cast<hknpCsJacRange*>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}
}   // namespace ns_hknpStreamContactSolver_allocateTemps
