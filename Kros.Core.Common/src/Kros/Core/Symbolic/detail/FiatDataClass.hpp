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

#ifndef Kros_Core_Symbolic_detail_FiatDataClass_hpp
#define Kros_Core_Symbolic_detail_FiatDataClass_hpp

#include <memory>
#include <unordered_set>

#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits/Base.hpp"

namespace Kros::Core
{
	class ConceptClass;
	class DataClass;
	struct DataClassInfo;
	class Object;
	class OpaqueClass;

	namespace detail
	{
		struct FiatDataClassImpl;
	}

	class FiatDataClass
	{
		public:
			static FiatDataClass symbolic_type();

			template <typename T>
			static FiatDataClass Export();

			FiatDataClass(Symbol name, DataClassInfo info);
			~FiatDataClass();

			Symbol GetName() const;
			const DataClassInfo& GetInfo() const;

			bool operator ==(const FiatDataClass& rhs) const;
			bool operator !=(const FiatDataClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			bool SubtypeOf(const ConceptClass& type) const;
			bool SubtypeOf(const DataClass& type) const;
			inline bool SubtypeOf(const OpaqueClass& type) const { return false; }
		private:
			std::shared_ptr<detail::FiatDataClassImpl> mImpl;

			void Validate();
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::FiatDataClass>
	{
		inline size_t operator ()(const Kros::Core::FiatDataClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
