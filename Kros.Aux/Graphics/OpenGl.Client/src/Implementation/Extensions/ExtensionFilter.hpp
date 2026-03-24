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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_ExtensionFilter_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_ExtensionFilter_hpp

#include <optional>
#include <string>
#include <type_traits>
#include <variant>

#include "Extension.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	enum class ExtensionPlatformFlags
	{
		Any					= 0x0,
		AnyKnown			= 0x1,
		PlatformGeneric		= 0x2 | AnyKnown,
		PlatformSpecific	= 0x4 | AnyKnown,
	};

	enum class ExtensionVendorFlags
	{
		Any					= 0x00,
		AnyKnown			= 0x01,
		VendorUnknown		= 0x02 | AnyKnown,
		VendorGeneric		= 0x04 | AnyKnown,
		ArbApproved			= 0x08 | VendorGeneric | AnyKnown,
		VendorSpecific		= 0x10 | AnyKnown,
		Experimental		= 0x20 | AnyKnown,
	};

	inline ExtensionPlatformFlags operator|(ExtensionPlatformFlags lhs, ExtensionPlatformFlags rhs)
	{
		return
			ExtensionPlatformFlags
			(
				std::underlying_type_t<ExtensionPlatformFlags>(lhs) |
				std::underlying_type_t<ExtensionPlatformFlags>(rhs)
			);
	}

	inline ExtensionPlatformFlags operator&(ExtensionPlatformFlags lhs, ExtensionPlatformFlags rhs)
	{
		return
			ExtensionPlatformFlags
			(
				std::underlying_type_t<ExtensionPlatformFlags>(lhs) &
				std::underlying_type_t<ExtensionPlatformFlags>(rhs)
			);
	}

	inline ExtensionVendorFlags operator|(ExtensionVendorFlags lhs, ExtensionVendorFlags rhs)
	{
		return
			ExtensionVendorFlags
			(
				std::underlying_type_t<ExtensionVendorFlags>(lhs) |
				std::underlying_type_t<ExtensionVendorFlags>(rhs)
			);
	}

	inline ExtensionVendorFlags operator&(ExtensionVendorFlags lhs, ExtensionVendorFlags rhs)
	{
		return
			ExtensionVendorFlags
			(
				std::underlying_type_t<ExtensionVendorFlags>(lhs) &
				std::underlying_type_t<ExtensionVendorFlags>(rhs)
			);
	}

	class ExtensionFilter
	{
		friend class OpenGl::ExtensionLayer;

		public:
			ExtensionFilter(bool allowed);
			ExtensionFilter(ExtensionPlatformFlags platform, bool allowed);
			ExtensionFilter(ExtensionPlatform platform, bool allowed);
			ExtensionFilter(ExtensionVendorFlags vendor, bool allowed);
			ExtensionFilter(ExtensionVendor vendor, bool allowed);
			ExtensionFilter(const ExtensionName &name, bool allowed);

			ExtensionFilter
			(
				std::variant<ExtensionPlatformFlags, ExtensionPlatform> platform,
				std::variant<ExtensionVendorFlags, ExtensionVendor> vendor,
				bool allowed
			);

			ExtensionFilter
			(
				std::variant<ExtensionPlatformFlags, ExtensionPlatform> platform,
				std::variant<ExtensionVendorFlags, ExtensionVendor> vendor,
				std::optional<std::string> shortName,
				bool allowed
			);

			void Apply(const Extension &extension, bool &allowed) const;
		private:
			std::variant<ExtensionPlatformFlags, ExtensionPlatform> mPlatform;
			std::variant<ExtensionVendorFlags, ExtensionVendor> mVendor;
			std::optional<std::string> mShortName;
			bool mAllowed;
	};
}
}
}
}

#endif
