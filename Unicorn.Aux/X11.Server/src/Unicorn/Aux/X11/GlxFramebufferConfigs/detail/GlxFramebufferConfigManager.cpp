#include "GlxFramebufferConfigManager.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;

GlxFramebufferConfigManager::GlxFramebufferConfigManager() :
	ObjectManager(0)
{
}

GlxFramebufferConfig *GlxFramebufferConfigManager::GetGlxFramebufferConfig(uint32_t id)
{
	GlxFramebufferConfig *out;

	if (TryGetObject(id, out))
		return out;
	else
		throw invalid_argument("Invalid Glx Framebuffer Config ID");
}

GlxFramebufferConfig *GlxFramebufferConfigManager::CreateGlxFramebufferConfig
(const GlxFramebufferConfigInfo &info)
{
	GlxFramebufferConfig *glxFbConfig = new GlxFramebufferConfig(info);
	AddObject(glxFbConfig);
	return glxFbConfig;
}
