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

#include "ObjectEncodingType.hpp"

#ifndef Kros_Core_Symbolic_detail_ObjectDataView_hpp
#define Kros_Core_Symbolic_detail_ObjectDataView_hpp

#include <Kros/Utils/array_view.hpp>

#include "Kros/Core/Symbolic/detail/ObjectDataMeta.hpp"

namespace Kros::Core::detail
{
	struct ObjectDataView
	{
		ObjectEncodingType Type;
		Utils::array_view<uint8_t> CanonicalEncoded;
		const ObjectDataMeta* Meta;

		bool HasMemberOverride(Symbol field) const;
		Object GetMemberOverride(Symbol field) const;
	};
}

#endif
