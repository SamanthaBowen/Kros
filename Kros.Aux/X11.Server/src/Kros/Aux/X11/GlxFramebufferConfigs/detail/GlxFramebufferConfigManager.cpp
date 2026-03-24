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

#include "GlxFramebufferConfigManager.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;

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
