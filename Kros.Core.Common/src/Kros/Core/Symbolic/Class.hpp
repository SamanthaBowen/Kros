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

#ifndef Kros_Core_Symbolic_Class_hpp
#define Kros_Core_Symbolic_Class_hpp

#include "ConceptClass.hpp"
#include "DataClass.hpp"
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	class Object;

	namespace detail
	{
		template <typename T, typename Enabled>
		struct ObjectCaster;
	}

	class Class
	{
		template <typename T, typename Enabled>
		friend struct detail::ObjectCaster;

		public:
			template <typename T>
			friend const T* get_if(const Class* obj);

			template <typename T>
			friend T* get_if(Class* obj);

			template <typename S>
			friend auto& operator <<(S& lhs, const Class& rhs)
			{
				return lhs << rhs.to_string();
			}

			Class(ConceptClass other);
			Class(DataClass other);
			Class(OpaqueClass other);

			operator Object() const;

			bool operator ==(const Class& rhs) const;
			bool operator !=(const Class& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			bool SubtypeOf(const Class& type) const;
			bool SubtypeOf(const ConceptClass& type) const;
			bool SubtypeOf(const DataClass& type) const;
			bool SubtypeOf(const OpaqueClass& type) const;
		private:
			using ValueVariant =
				std::variant
				<
					ConceptClass, DataClass, OpaqueClass
				>;

			static ValueVariant MakeValueVariant(const Object& obj);

			ValueVariant mValue;

			Class(ValueVariant value);
		public:
			template <typename Visitor>
			inline auto visit(Visitor&& visitor) const -> decltype(std::visit(std::forward<Visitor>(visitor), std::declval<ValueVariant>()))
			{
				return std::visit(std::forward<Visitor>(visitor), mValue);
			}
	};

	template <typename Visitor>
	inline auto visit(Visitor&& visitor, const Class& obj)
	{
		return obj.visit(std::forward<Visitor>(visitor));
	}

	template <typename T>
	inline const T* get_if(const Class* obj)
	{
		return get_if<T>(&obj->mValue);
	}

	template <typename T>
	inline T* get_if(Class* obj)
	{
		return get_if<T>(&obj->mValue);
	}

	inline Class::Class(ConceptClass other) :
		mValue(std::move(other))
	{
	}

	inline Class::Class(DataClass other) :
		mValue(std::move(other))
	{
	}

	inline Class::Class(OpaqueClass other) :
		mValue(std::move(other))
	{
	}

	inline Class::Class(ValueVariant other) :
		mValue(std::move(other))
	{
	}

	inline bool Class::operator ==(const Class& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool Class::operator !=(const Class& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t Class::hash_code() const
	{
		return std::hash<ValueVariant>()(mValue);
	}

	inline bool Class::SubtypeOf(const Class& type) const
	{
		return type.visit([this](const auto& c) { return SubtypeOf(c); });
	}

	inline bool Class::SubtypeOf(const ConceptClass& type) const
	{
		return visit([&type](const auto& c) { return c.SubtypeOf(type); });
	}

	inline bool Class::SubtypeOf(const DataClass& type) const
	{
		return visit([&type](const auto& c) { return c.SubtypeOf(type); });
	}

	inline bool Class::SubtypeOf(const OpaqueClass& type) const
	{
		return visit([&type](const auto& c) { return c.SubtypeOf(type); });
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Class>
	{
		inline size_t operator ()(const Kros::Core::Class& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Object.hpp"

#endif
