#ifndef Unicorn_Aux_X11_Visuals_detail_GlxFramebufferConfigManager_hpp
#define Unicorn_Aux_X11_Visuals_detail_GlxFramebufferConfigManager_hpp

#include "Unicorn/Aux/X11/detail/ObjectManager.hpp"
#include "Unicorn/Aux/X11/LowProtocol/Blob.hpp"

#include "../GlxFramebufferConfig.hpp"

namespace Unicorn::Aux::X11
{
	class Screen;
	class Server;

	namespace detail
	{
		class GlxFramebufferConfigManager :
			ObjectManager<GlxFramebufferConfig>
		{
			friend X11::Screen;
			friend X11::Server;

			public:
				GlxFramebufferConfigManager();

				GlxFramebufferConfig *GetGlxFramebufferConfig(uint32_t id);
			private:
				GlxFramebufferConfig *CreateGlxFramebufferConfig
				(
					const GlxFramebufferConfigInfo &info
				);
		};
	}
}

#endif
