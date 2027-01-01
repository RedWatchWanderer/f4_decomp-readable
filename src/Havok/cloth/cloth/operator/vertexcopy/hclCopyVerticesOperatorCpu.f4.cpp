// Functions of Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <Windows.h>
#include <intrin.h>

// @f4 0x141e27370  Havok/cloth/cloth/operator/vertexcopy/hclCopyVerticesOperatorCpu.cpp:21
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void addTimerCommand(const char* name)
    {
        TimerCommand* command = m_end;
        if (command < m_capacityMinus16) {
            command->name = name;
            command->time = static_cast<unsigned int>(__rdtsc());
            m_end = command + 1;
        }
    }

private:
    struct TimerCommand {
        const char* name;
        unsigned int time;
        unsigned int time1;
    };
    TimerCommand* m_start;
    TimerCommand* m_end;
    TimerCommand* m_capacity;
    TimerCommand* m_capacityMinus16;
};

class CopyVerticesTimer {
public:
    CopyVerticesTimer() : stream(hkMonitorStream::getInstance()) { stream.addTimerCommand("TtCopy vertices"); }
    ~CopyVerticesTimer() { stream.addTimerCommand("Et"); }
private:
    hkMonitorStream& stream;
};

class hclBuffer {
public:
    struct VertexChannel {
        void* m_bufferStart;
        char beforeFlags[8];
        unsigned char flags;
        char afterFlags[23];
        bool isSimd() const { return (flags & 1) != 0; }
    };
    char beforeChannels[0x10];
    VertexChannel positions;
    VertexChannel normals;
};

class hclCopyVerticesOperator {
public:
    hkResult executeCpu(const hclBuffer& input, const hclBuffer& output) const;

protected:
    hkResult _execute_simd_PN(const hclBuffer&, const hclBuffer&) const;
    hkResult _execute_float_PN(const hclBuffer&, const hclBuffer&) const;
    hkResult _execute_simd_P(const hclBuffer&, const hclBuffer&) const;
    hkResult _execute_float_P(const hclBuffer&, const hclBuffer&) const;

private:
    char beforeCopyNormals[0x34];
    bool m_copyNormals;
};

// src: PC_PDB_2019 0x141e27370
hkResult hclCopyVerticesOperator::executeCpu(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    CopyVerticesTimer timer;
    if (m_copyNormals && meshIn.normals.m_bufferStart && meshOut.normals.m_bufferStart) {
        if (meshIn.positions.isSimd() && meshIn.normals.isSimd() && meshOut.positions.isSimd() && meshOut.normals.isSimd())
            return _execute_simd_PN(meshIn, meshOut);
        return _execute_float_PN(meshIn, meshOut);
    }
    if (meshIn.positions.isSimd() && meshOut.positions.isSimd())
        return _execute_simd_P(meshIn, meshOut);
    return _execute_float_P(meshIn, meshOut);
}
