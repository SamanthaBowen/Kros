/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_X11_Visuals_detail_GlxFramebufferConfigManager_hpp
#define Kros_Aux_X11_Visuals_detail_GlxFramebufferConfigManager_hpp

#include "Kros/Aux/X11/detail/ObjectManager.hpp"
#include "Kros/Aux/X11/LowProtocol/Blob.hpp"

#include "../GlxFramebufferConfig.hpp"

namespace Kros::Aux::X11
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
