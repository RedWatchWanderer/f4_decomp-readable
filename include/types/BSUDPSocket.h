// BSUDPSocket: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSocketError;
struct sockaddr_in;

class BSUDPSocket
{
public:
    BSSocketError Receive(char *, int, unsigned __int64 &, sockaddr_in &) const;
    void SetOptions() const;

    unsigned __int64 Socket;   // 0x0
};   // 0x8
