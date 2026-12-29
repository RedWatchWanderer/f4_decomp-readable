// BSCompanionAutodiscover: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/BSCompanionThread.h"
#include "types/BSUDPSocket.h"

struct sockaddr_in;

class BSCompanionAutodiscover : public BSTSingletonSDM<BSCompanionAutodiscover,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSCompanionAutodiscover();
    void RespondToRequest(const sockaddr_in &) const;
    void Run();

    BSUDPSocket Socket;   // 0x10
    BSCompanionThread Thread;   // 0x18
    bool bShouldRun;   // 0x78
    bool bIsBusy;   // 0x79
};   // 0x80
