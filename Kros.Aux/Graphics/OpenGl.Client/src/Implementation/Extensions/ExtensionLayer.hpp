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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_ExtensionLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_ExtensionLayer_hpp

#include <optional>
#include <vector>

#include "Extension.hpp"
#include "ExtensionFilter.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class ExtensionLayer
	{
		friend class Context;

		public:
			const std::vector<Extension> &GetActiveExtensions();
			const std::string &GetActiveExtensionsString();
		private:
			std::vector<ExtensionFilter> mFilters;
			std::vector<Extension> mActiveExtensions;
			std::optional<std::string> mActiveExtensionsString;

			ExtensionLayer();
			bool GetIsAllowed(const Extension &extension) const;
			void UpdateActiveExtensionsString();
	};

	inline const std::vector<Extension> &ExtensionLayer::GetActiveExtensions()
	{
		return mActiveExtensions;
	}
}
}
}
}

#endif
