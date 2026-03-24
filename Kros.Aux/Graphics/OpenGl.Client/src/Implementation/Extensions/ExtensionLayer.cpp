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

#include "ExtensionLayer.hpp"

#include <iostream>

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

ExtensionLayer::ExtensionLayer()
{
	// Default Disallow
	mFilters.emplace_back(false);

	// Allow ARB Approved
	mFilters.emplace_back(ExtensionVendorFlags::ArbApproved, true);

	// White List
	mFilters.emplace_back("GL_ARB_multitexture", true);
	mFilters.emplace_back("GL_ARB_shader_objects", true);
	mFilters.emplace_back("GL_ARB_es3_2_compatibility", true);
	mFilters.emplace_back("GL_ARB_gpu_shader_int64", true);
	mFilters.emplace_back("GL_ARB_gl_spirv", true);
	mFilters.emplace_back("GL_EXT_blend_func_seperate", true);
	mFilters.emplace_back("GL_EXT_blend_equation_seperate", true);
	mFilters.emplace_back("GL_EXT_framebuffer_object", true);
	mFilters.emplace_back("GL_EXT_blend_minmax", true);
	mFilters.emplace_back("GL_EXT_debug_label", true);

	// Black List
	mFilters.emplace_back("GL_ARB_parallel_shader_compile", false);
	mFilters.emplace_back("GL_ARB_polygon_offset_clamp", false);
	mFilters.emplace_back("GL_KHR_parallel_shader_compile", false);

	// Load Extensions

	int extensionsCount;
	OriginalGet(GL_NUM_EXTENSIONS, &extensionsCount);
	mActiveExtensions.reserve(extensionsCount);

	for (int i = 0; i < extensionsCount; ++i)
	{
		const GLubyte *extensionNameCstr;
		OriginalGet(GL_EXTENSIONS, i, &extensionNameCstr);

		ExtensionName extensionName = string((const char *)(extensionNameCstr));
		auto extension = Extension(extensionName);

		if (GetIsAllowed(extension))
		{
			cout
				<< "Extension: "
				<< to_string(extensionName.GetPlatform())
				<< " " << to_string(extensionName.GetVendor())
				<< " " << extensionName.GetShortName()
				<< endl;

			mActiveExtensions.push_back(std::move(extension));
		}
	}
}

const string &ExtensionLayer::GetActiveExtensionsString()
{
	if (!mActiveExtensionsString)
		UpdateActiveExtensionsString();

	return *mActiveExtensionsString;
}

bool ExtensionLayer::GetIsAllowed(const Extension &extension) const
{
	bool allowed = true;

	for (const auto &filter : mFilters)
		filter.Apply(extension, allowed);

	return allowed;
}

void ExtensionLayer::UpdateActiveExtensionsString()
{
	mActiveExtensionsString = string();

	bool first = true;
	for (auto &&extension : mActiveExtensions)
	{
		if (first)
		{
			*mActiveExtensionsString += extension.GetName().GetFullName();
			first = false;
		}
		else
			*mActiveExtensionsString += (" " + extension.GetName().GetFullName());
	}
}
