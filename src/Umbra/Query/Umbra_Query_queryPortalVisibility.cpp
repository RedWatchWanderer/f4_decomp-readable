#include "shared/umbra_query.h"

namespace Umbra {
// src: PC_PDB_2019 0x1428b5430
Query::ErrorCode Query::queryPortalVisibility(unsigned int flags, const Visibility& visibility, const CameraTransform& camera, float distance,
    float accurateOcclusionThreshold, const ObjectDistanceParams* distanceParams, int jobIndex, int numTotalJobs, int gridWidth)
{
    QueryContext context(getImplementation<QueryState>(this), flags);
    if (!context.getState()->m_tome)
        return ERROR_NO_TOME;

    // Each job sees a part of the picture: one of up to 4 x 4 parts.
    if (numTotalJobs < 1 || numTotalJobs > 16 || jobIndex < 0 || jobIndex >= numTotalJobs || gridWidth < 0 || gridWidth > 4 ||
        (gridWidth && (numTotalJobs % gridWidth || numTotalJobs / gridWidth > 4)))
        return ERROR_INVALID_ARGUMENT;

    const ImpCameraTransform* impCamera = getImplementation<const ImpCameraTransform>(&camera);
    const float(&m)[4][4] = impCamera->m_cameraToWorld;
    // A matrix that is a multiple of the unit matrix is refused.
    if (!impCamera->m_isSeparate && m[0][0] == m[1][1] && m[1][1] == m[2][2] && m[0][1] == 0.0f && m[0][2] == 0.0f && m[1][2] == 0.0f &&
        m[1][0] == 0.0f && m[2][0] == 0.0f && m[2][1] == 0.0f)
    {
        context.m_error = ERROR_INVALID_ARGUMENT;
        return context.m_error;
    }

    Transformer transformer(*impCamera, distance, jobIndex, numTotalJobs, gridWidth);
    if (flags & DEBUGFLAG_VIEW_FRUSTUM)
        context.visualizeFrustum(transformer, Vector4(1.0f, 1.0f, 0.0f, 1.0f));

    if (!context.usesSpu())
    {
        VisibilityResult result(context, visibility, transformer, true);
        if (context.m_error != ERROR_OK)
            return context.m_error;

        if (!(flags & QUERYFLAG_REFERENCE))
        {
            const AABB noStartBounds;
            PortalCuller* culler = new (context.getAllocator()->allocate(sizeof(PortalCuller), NULL))
                PortalCuller(&context, &transformer, accurateOcclusionThreshold, getImplementation<const ImpObjectDistanceParams>(distanceParams), 1024, 4096);
            if (!culler)
                return ERROR_OUT_OF_MEMORY;
            if (context.m_error == ERROR_OK)
                context.m_error = culler->execute(
                    result, !(flags & QUERYFLAG_IGNORE_OBJECT_OPTIMIZATIONS), (flags & QUERYFLAG_IGNORE_CAMERA_POSITION) != 0, noStartBounds, -1);
            culler->~PortalCuller();
            context.getAllocator()->deallocate(culler);
        }
        else
        {
            PortalRayTracer* tracer = new (context.getAllocator()->allocate(sizeof(PortalRayTracer), NULL))
                PortalRayTracer(&context, transformer.getCameraPos(), getImplementation<const ImpObjectDistanceParams>(distanceParams), &transformer);
            if (!tracer)
                return ERROR_OUT_OF_MEMORY;
            context.m_error = tracer->execute(result);
            tracer->~PortalRayTracer();
            context.getAllocator()->deallocate(tracer);
        }
    }
    else
    {
        // This branch leaves no code on this platform, only traces: the cleanup of the wrapper, and that the flags and the
        // threshold have addresses. The steps are put together from the names of the functions of QueryWrapper.
        QueryWrapper wrapper(context);
        wrapper.put(&flags, 0);
        wrapper.put(&visibility);
        wrapper.put(&camera, 2);
        wrapper.put(&distance, 3);
        wrapper.put(&accurateOcclusionThreshold, 4);
        wrapper.put(distanceParams, 5);
        wrapper.put(&jobIndex, 6);
        wrapper.put(&numTotalJobs, 7);
        wrapper.put(&gridWidth, 8);
        wrapper.dispatch(QueryWrapper::PORTAL_VISIBILITY);
    }

    if (context.m_error == ERROR_OK && context.getState()->m_debugRenderer && (context.m_flags & DEBUGFLAG_VISIBILITY_LINES))
    {
        const OcclusionBuffer* buffer = getImplementation<const ImpVisibility>(&visibility)->m_outputBuffer;
        if (buffer)
            getImplementation<const ImpOcclusionBuffer>(buffer)->visualizeHull(&context);
    }
    return context.m_error;
}
}
