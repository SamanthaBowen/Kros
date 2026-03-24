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

#ifndef Kros_Core_Symbolic_Struct_hpp
#define Kros_Core_Symbolic_Struct_hpp

#include <map>
#include <Kros/Utils/Hash/hash.hpp>

namespace Kros::Core
{
	class Object;
	class Symbol;

	class Struct
	{
		public:
			Struct(std::map<Symbol, Object> memberOverrides);
			Struct(std::initializer_list<std::pair<const Symbol, Object>> memberOverrides);

			bool operator ==(const Struct& rhs) const;
			bool operator !=(const Struct& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			bool contains(Symbol symbol) const;
			const Object& at(Symbol symbol) const;
			Object& at(Symbol symbol);

			const std::map<Symbol, Object>& GetMemberOverrides() const;
			std::map<Symbol, Object>& GetMemberOverrides();
		private:
			std::map<Symbol, Object> mMemberOverrides;
	};
}

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/Symbol.hpp"

namespace Kros::Core
{
	inline Struct::Struct(std::map<Symbol, Object> memberOverrides) :
		mMemberOverrides(std::move(memberOverrides))
	{
	}

	inline Struct::Struct(std::initializer_list<std::pair<const Symbol, Object>> memberOverrides) :
		Struct(std::map<Symbol, Object>(std::move(memberOverrides)))
	{
	}

	inline bool Struct::operator ==(const Struct& rhs) const
	{
		return mMemberOverrides == rhs.mMemberOverrides;
	}

	inline bool Struct::operator !=(const Struct& rhs) const
	{
		return mMemberOverrides != rhs.mMemberOverrides;
	}

	inline size_t Struct::hash_code() const
	{
		return Utils::collection_hash(mMemberOverrides);
	}

	inline bool Struct::contains(Symbol symbol) const
	{
		// TODO: use C++20 contains
		return mMemberOverrides.count(symbol) > 0;
	}

	inline const Object& Struct::at(Symbol symbol) const
	{
		return mMemberOverrides.at(symbol);
	}

	inline Object& Struct::at(Symbol symbol)
	{
		return mMemberOverrides.at(symbol);
	}

	inline const std::map<Symbol, Object>& Struct::GetMemberOverrides() const
	{
		return mMemberOverrides;
	}

	inline std::map<Symbol, Object>& Struct::GetMemberOverrides()
	{
		return mMemberOverrides;
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Struct>
	{
		inline size_t operator ()(const Kros::Core::Struct& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
