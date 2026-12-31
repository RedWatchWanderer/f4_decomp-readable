#pragma once
#include "f4_common.h"

// An object that takes input events.  src: PC_PDB_2019 (class name)
class InputEvent;
class ButtonEvent;
class CharacterEvent;
class CursorMoveEvent;
class DeviceConnectEvent;
class KinectEvent;
class MouseMoveEvent;
class ThumbstickEvent;
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    virtual void HandleEvent(const CharacterEvent *);
    virtual void HandleEvent(const MouseMoveEvent *);
    virtual void HandleEvent(const CursorMoveEvent *);
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual void HandleEvent(const DeviceConnectEvent *);
    virtual void HandleEvent(const KinectEvent *);
    bool inputEventHandlingEnabled;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void HandleInputEvent(const InputEvent *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetInputEventHandlingEnabled(bool);
};
