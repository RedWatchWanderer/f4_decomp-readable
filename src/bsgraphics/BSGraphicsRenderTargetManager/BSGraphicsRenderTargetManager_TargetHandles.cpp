#include "shared/bs_containers.h"

namespace BSGraphics {
struct RenderTargetProperties;
struct DepthStencilTargetProperties;
struct CubeMapRenderTargetProperties;

class RenderTargetManager
{
public:
    template <class Properties> struct TTargetHandles;
};
}

namespace {
// The targets that the manager has made. Those with the same properties share one entry.
BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*> RenderTargetHandleA;
BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>*> DepthStencilTargetHandleA;
BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties>*> CubeMapRenderTargetHandleA;
}
