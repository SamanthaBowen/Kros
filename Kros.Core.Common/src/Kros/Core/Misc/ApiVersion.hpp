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

#ifndef Kros_Core_ApiVersion_hpp
#define Kros_Core_ApiVersion_hpp

#include "MajorVersion.hpp"

namespace Kros::Core
{
	struct ApiVersion
	{
		uint32_t Major;
		uint32_t Minor;
		
		constexpr MajorVersion GetMajorVersion() const;
	};
	
	inline constexpr MajorVersion ApiVersion::GetMajorVersion() const
	{
		return MajorVersion(Major);
	}
}

#endif
