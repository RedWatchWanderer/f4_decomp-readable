// FaceEmotionalIdles::TransitionRequestResult
// src: PDB
#pragma once

namespace FaceEmotionalIdles {
enum TransitionRequestResult
{
    TransitionQueuedSuccessfully = 0,
    HandleIsInvalid = -1,
    NoDirectTransitionExists = -2,
    NoSuchState = -3,
};
}
