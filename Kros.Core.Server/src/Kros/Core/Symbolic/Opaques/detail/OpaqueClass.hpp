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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClass_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClass_hpp

#include <functional>
#include <memory>

#include <Kros/Core/Symbolic/Nullable.hpp>

namespace Kros::Core
{
	class Function;
	class Object;
	class ConceptClass;
	class DataClass;
	class Opaque;
	class OpaqueAccess;
	class OpaqueClassCreation;
	class OpaqueClassInfo;
	class OpaqueClassInit;

	template <typename T>
	class OpaqueClassPrivate;

	namespace detail
	{
		class OpaqueStubImpl;
		class OpaqueClassImpl;

		template <typename T, typename Enabled>
		struct Serializer;

		template <typename T>
		class OpaqueClassExport;
	}

	class OpaqueClass
	{
		friend detail::OpaqueStubImpl;
		friend detail::OpaqueClassImpl;

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		template <typename T>
		friend class detail::OpaqueClassExport;

		public:
			static OpaqueClass symbolic_type();
			static OpaqueClass Create(OpaqueClassCreation creation);
			static OpaqueClass Create(OpaqueClassInfo info, std::function<OpaqueClassInit (OpaqueClassPrivate<void>)> classInitializer);

			template <typename T>
			static OpaqueClass Export();

			explicit OpaqueClass(std::shared_ptr<Opaque> other);
			~OpaqueClass();

			operator std::shared_ptr<Opaque>() const;
			operator Object() const;

			bool operator ==(const OpaqueClass& rhs) const;
			bool operator !=(const OpaqueClass& rhs) const;
			bool operator <(const OpaqueClass& rhs) const;
			// TODO: operator <=>

			size_t hash_code() const;

			OpaqueClassInfo GetInfo() const;
			bool SubtypeOf(const ConceptClass& type) const;
			bool SubtypeOf(const DataClass& type) const;
			bool SubtypeOf(const OpaqueClass& type) const;

			Nullable<Function> GetStandardConstructorFunction() const;
			std::shared_ptr<Opaque> CreateInstance(Object argument) const;
		private:
			std::shared_ptr<detail::OpaqueClassImpl> mImpl;

			OpaqueClass(std::shared_ptr<detail::OpaqueClassImpl> impl);
			OpaqueClass(std::nullptr_t impl);
	};

	inline bool OpaqueClass::operator ==(const OpaqueClass& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueClass::operator !=(const OpaqueClass& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline bool OpaqueClass::operator <(const OpaqueClass& rhs) const
	{
		// TODO: comapre IDs not pointers?
		return mImpl < rhs.mImpl;
	}

	inline size_t OpaqueClass::hash_code() const
	{
		return std::hash<std::shared_ptr<const detail::OpaqueClassImpl>>()(mImpl);
	}
};

#include <Kros/Core/Symbolic/ConceptClass.hpp>

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueClass>
	{
		inline size_t operator ()(const Kros::Core::OpaqueClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
