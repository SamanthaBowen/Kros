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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFunc_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFunc_hpp

#include <memory>

namespace Kros::Core
{
	class ConstructorInfo;
	class Object;
	class Opaque;
	class OpaqueConstructor;
	class OpaqueClass;

	namespace detail
	{
		class OpaqueClassImpl;
		class OpaqueClassPrivateImpl;
		class OpaqueConstructorFuncImpl;
		class OpaqueStubImpl;
	}

	class OpaqueConstructorFunc
	{
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueClassPrivateImpl;
		friend detail::OpaqueConstructorFuncImpl;
		friend detail::OpaqueStubImpl;

		public:
			static OpaqueClass symbolic_type();

			explicit OpaqueConstructorFunc(std::shared_ptr<Opaque> other);
			~OpaqueConstructorFunc();

			operator std::shared_ptr<Opaque>() const;

			bool operator ==(const OpaqueConstructorFunc& rhs) const;
			bool operator !=(const OpaqueConstructorFunc& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			ConstructorInfo GetInfo() const;
			OpaqueClass GetConstructedClass() const;

			OpaqueConstructor Apply(Object arg) const;
		private:
			std::shared_ptr<detail::OpaqueConstructorFuncImpl> mImpl;

			OpaqueConstructorFunc(std::shared_ptr<detail::OpaqueConstructorFuncImpl> impl);
	};

	inline bool OpaqueConstructorFunc::operator ==(const OpaqueConstructorFunc& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueConstructorFunc::operator !=(const OpaqueConstructorFunc& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t OpaqueConstructorFunc::hash_code() const
	{
		return std::hash<std::shared_ptr<detail::OpaqueConstructorFuncImpl>>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueConstructorFunc>
	{
		inline size_t operator ()(const Kros::Core::OpaqueConstructorFunc& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp"

#endif
