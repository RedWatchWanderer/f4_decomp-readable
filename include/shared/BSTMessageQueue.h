// BSTMessageQueue: class template, the interface of every message queue of the engine
// src: PDB 1.10.155 type records (virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"

template <class T>
class BSTMessageQueue {
public:
    // virtual functions in vftable order
    virtual ~BSTMessageQueue();
    virtual bool Push(const T &) = 0;
    virtual bool TryPush(const T &) = 0;
    virtual bool Pop(T &) = 0;
    virtual bool TryPop(T &) = 0;
};   // 0x8
