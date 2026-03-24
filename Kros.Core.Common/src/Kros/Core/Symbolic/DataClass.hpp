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

#ifndef Kros_Core_Symbolic_DataClass_hpp
#define Kros_Core_Symbolic_DataClass_hpp

#include <memory>

#include "detail/FiatDataClass.hpp"

namespace Kros::Core
{
	class Context;
	class Object;
	class ConceptClass;
	class DataClassInfo;
	class FiatConceptClass;
	class FiatDataClass;
	class OpaqueClass;
	class Symbol;

	namespace detail
	{
		struct ObjectData;
		struct ObjectDataView;
		class ObjectEncodingType;

		template <typename T, typename Enabled>
		class ObjectCaster;
	}

	class DataClass
	{
		friend Context;
		friend Object;
		friend detail::ObjectData;
		friend detail::ObjectDataView;
		friend detail::ObjectEncodingType;

		template <typename T, typename Enabled>
		friend class detail::ObjectCaster;

		public:
			static FiatConceptClass symbolic_type();

			DataClass(FiatDataClass other);

			explicit operator FiatDataClass() const;

			bool operator ==(const DataClass& rhs) const;
			bool operator !=(const DataClass& rhs) const;
			bool operator <(const DataClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			// TODO: Replace return type with std::strong_ordering.
			int arbitrary_compare(const DataClass& rhs) const;

			bool IsFiatDataClass() const;
			bool SubtypeOf(const ConceptClass& type) const;
			bool SubtypeOf(const DataClass& type) const;
			inline bool SubtypeOf(const OpaqueClass& type) const { return false; }

			const DataClassInfo& GetInfo() const;
			const std::unordered_set<Symbol>& GetCanonicalFields() const;
		private:
			using ImplVariant =
				std::variant
				<
					FiatDataClass
				>;

			static ImplVariant MakeImplVariant(const Object& obj);

			ImplVariant mImpl;

			DataClass(ImplVariant value);
			Symbol GetPreferredCanonicalField() const;
	};
}

#include "detail/FiatDataClass.hpp"

namespace Kros::Core
{
	inline bool DataClass::operator ==(const DataClass& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool DataClass::operator !=(const DataClass& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline bool DataClass::operator <(const DataClass& rhs) const
	{
		return arbitrary_compare(rhs) < 0;
	}

	inline size_t DataClass::hash_code() const
	{
		return std::hash<ImplVariant>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::DataClass>
	{
		inline size_t operator ()(const Kros::Core::DataClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
