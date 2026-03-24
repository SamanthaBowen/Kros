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

#ifndef Kros_Core_Symbolic_ConceptClass_hpp
#define Kros_Core_Symbolic_ConceptClass_hpp

#include <memory>

#include "detail/FiatConceptClass.hpp"

namespace Kros::Core
{
	class Object;
	class DataClass;
	class OpaqueClass;
	struct OpaqueClassInfo;
	class FiatDataClass;

	namespace detail
	{
		class OpaqueClassImpl;

		template <typename T, typename Enabled>
		struct ObjectCaster;
	}

	class ConceptClass
	{
		friend FiatDataClass;
		friend detail::OpaqueClassImpl;

		public:
			template <typename T, typename Enabled>
			friend struct detail::ObjectCaster;

			ConceptClass(FiatConceptClass other);

			bool operator ==(const ConceptClass& rhs) const;
			bool operator !=(const ConceptClass& rhs) const;
			bool operator <(const ConceptClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			// TODO: Replace return type with std::strong_ordering.
			int arbitrary_compare(const ConceptClass& rhs) const;

			bool SubtypeOf(const ConceptClass& type) const;
			bool SubtypeOf(const DataClass& type) const;
			bool SubtypeOf(const OpaqueClass& type) const;

			const ConceptClassInfo& GetInfo() const;
		private:
			using ImplVariant =
				std::variant
				<
					FiatConceptClass
				>;

			static ImplVariant MakeImplVariant(const Object& obj);

			ImplVariant mValue;

			ConceptClass(ImplVariant value);

			bool GetIsCompliedBy(const DataClassInfo& info) const;
			bool GetIsCompliedBy(const OpaqueClassInfo& info) const;
	};

	inline ConceptClass::ConceptClass(FiatConceptClass other) :
		mValue(std::move(other))
	{
	}

	inline ConceptClass::ConceptClass(ImplVariant value) :
		mValue(std::move(value))
	{
	}

	inline bool ConceptClass::operator ==(const ConceptClass& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool ConceptClass::operator !=(const ConceptClass& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline bool ConceptClass::operator <(const ConceptClass& rhs) const
	{
		return arbitrary_compare(rhs) < 0;
	}

	inline size_t ConceptClass::hash_code() const
	{
		return std::hash<ImplVariant>()(mValue);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::ConceptClass>
	{
		inline size_t operator ()(const Kros::Core::ConceptClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
