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

#ifndef Kros_Core_Symbolic_detail_FiatDataClassImpl_hpp
#define Kros_Core_Symbolic_detail_FiatDataClassImpl_hpp

#include <memory>
#include <unordered_set>

#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/DataClassInfo.hpp"

namespace Kros::Core::detail
{
	struct FiatDataClassImpl
	{
		Symbol Name;
		DataClassInfo Info;

		bool operator ==(const FiatDataClassImpl& rhs) const;
		bool operator !=(const FiatDataClassImpl& rhs) const;

		size_t hash_code() const;
	};

	inline bool FiatDataClassImpl::operator ==(const FiatDataClassImpl& rhs) const
	{
		return
			(Name == rhs.Name) and
			(Info == rhs.Info);
	}

	inline bool FiatDataClassImpl::operator !=(const FiatDataClassImpl& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t FiatDataClassImpl::hash_code() const
	{
		return Utils::combined_hash(Name, Info);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::detail::FiatDataClassImpl>
	{
		inline size_t operator ()(const Kros::Core::detail::FiatDataClassImpl& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
