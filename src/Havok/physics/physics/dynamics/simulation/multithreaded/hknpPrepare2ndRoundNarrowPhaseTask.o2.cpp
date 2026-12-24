// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1418fc910
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0xc];
    int m3c; // +0x3c
    void* m40; // +0x40
    uint8_t pad48[0x8];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

extern unsigned char hknpPrepare2ndRoundNarrowPhaseTask_vftable[];

Object* hknpPrepare2ndRoundNarrowPhaseTask_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = hknpPrepare2ndRoundNarrowPhaseTask_vftable;
    apArg1->m18 = apArg3;
    apArg1->m28 = 0;
    (&apArg1->m20)[0] = apArg4;
    apArg1->m3c = 0;
    apArg1->m40 = 0;
    apArg1->m58 = 1;
    apArg1->m50 = apArg5;
    return apArg1;
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_ctor

// @f4 0x1418fc960
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_setOutputTasks {
// src: PC_PDB_2019 0x1418fc960
class hknpNarrowPhaseTask;
class hknpPrepare2ndRoundNarrowPhaseTask {
public:
    void setOutputTasks(class hknpNarrowPhaseTask *, class hknpNarrowPhaseTask *);
};

void hknpPrepare2ndRoundNarrowPhaseTask::setOutputTasks(class hknpNarrowPhaseTask * arg0, class hknpNarrowPhaseTask *)
{
    *reinterpret_cast<class hknpNarrowPhaseTask **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x28) = arg0;
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_setOutputTasks
