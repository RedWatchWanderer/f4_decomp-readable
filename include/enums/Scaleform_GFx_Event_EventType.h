// Scaleform::GFx::Event::EventType
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace GFx
    {
        namespace Event_EventType
        {
            enum EventType
            {
                Unknown,
                MouseMove,
                MouseDown,
                MouseUp,
                MouseWheel,
                KeyDown,
                KeyUp,
                SceneResize,
                SetFocus,
                KillFocus,
                TouchBegin,
                TouchEnd,
                TouchMove,
                TouchTap,
                GestureBegin,
                Gesture,
                GestureEnd,
                GestureSimple,
                GamePadAnalog,
                OrientationChanged,
                AppLifecycle,
                DoShowMouse,
                DoHideMouse,
                DoSetMouseCursor,
                EnableClipping,
                DisableClipping,
                Accelerometer,
                Geolocation,
                Status,
                Char,
                IME,
            };
        }
    }
}
