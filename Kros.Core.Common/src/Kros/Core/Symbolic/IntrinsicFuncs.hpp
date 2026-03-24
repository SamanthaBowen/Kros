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

#ifndef Kros_Core_Symbolic_IntrinsicFuncs_hpp
#define Kros_Core_Symbolic_IntrinsicFuncs_hpp

#include <memory>
#include <unordered_set>

#include <Kros/Utils/Hash/hash.hpp>

#include "Symbol.hpp"

namespace Kros::Core
{
	class Object;
	class Function;
	class FiatDataClass;

	namespace detail
	{
		template <typename T, typename Enabled>
		struct Serializer;
	}

	namespace Standard::PrivateAccess
	{
		Function value();
	}

	class IntrinsicFunc
	{
		friend Function Standard::PrivateAccess::value();

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		public:
			static FiatDataClass symbolic_type();

			Symbol GetName() const;

			bool operator ==(const IntrinsicFunc& rhs) const;
			bool operator !=(const IntrinsicFunc& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			Object Apply(Object arg) const;
		private:
			Symbol mName;

			IntrinsicFunc(Symbol name);
	};

	inline bool IntrinsicFunc::operator ==(const IntrinsicFunc& rhs) const
	{
		return (mName == rhs.mName);
	}

	inline bool IntrinsicFunc::operator !=(const IntrinsicFunc& rhs) const
	{
		return *this != rhs;
	}

	inline size_t IntrinsicFunc::hash_code() const
	{
		return Utils::combined_hash(mName);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::IntrinsicFunc>
	{
		inline size_t operator ()(const Kros::Core::IntrinsicFunc& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "detail/FiatDataClass.hpp"

#endif
