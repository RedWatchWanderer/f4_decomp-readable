// WeaponAnimationGraphManagerHolder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"

struct BSAnimationGraphEvent;
class IAnimationGraphManagerHolder;
class NiAVObject;

class WeaponAnimationGraphManagerHolder : public IAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~WeaponAnimationGraphManagerHolder();
    virtual void SetManagerAsDependent(IAnimationGraphManagerHolder &);
    virtual void DetachWeaponManagerImpl(IAnimationGraphManagerHolder &);
    bool TargetWeaponManager(NiAVObject &);
    virtual int ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);

    __declspec(align(8)) uint8_t spAnimationGraphManager[0x8];   // BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>, 0x18
    __declspec(align(4)) uint8_t hOwner[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x20
};   // 0x28
