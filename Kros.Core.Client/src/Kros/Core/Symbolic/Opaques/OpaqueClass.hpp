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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueClass_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClass_hpp

#include <memory>

namespace Kros::Core
{
	class Object;
	class ConceptClass;
	class DataClass;
	class Opaque;
	class OpaqueClassInfo;

	namespace detail
	{
		class OpaqueStubImpl;
		class OpaqueClassImpl;

		template <typename T, typename Enabled>
		struct Serializer;
	}

	class OpaqueClass
	{
		friend Opaque;
		friend detail::OpaqueStubImpl;
		friend detail::OpaqueClassImpl;

		template <typename T, typename Enabled>
		friend struct detail::Serializer;

		public:
			static OpaqueClass symbolic_type();
			static OpaqueClass Create(OpaqueClassInfo info);
			static OpaqueClass Create();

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

#include <Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp>

namespace Kros::Core
{
	inline OpaqueClass OpaqueClass::Create()
	{
		return Create(OpaqueClassInfo());
	}
}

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
