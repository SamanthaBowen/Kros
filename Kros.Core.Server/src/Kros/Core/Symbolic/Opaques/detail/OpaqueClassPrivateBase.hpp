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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateBase_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateBase_hpp

#include <memory>

namespace Kros::Core
{
	class BaseConstructor;
	struct ConstructorInfo;
	class Function;
	class Object;
	class Opaque;
	class OpaqueStub;
	class OpaqueClass;
	class OpaqueConstructorFunc;
	class OpaqueConstructorFuncData;

	namespace detail
	{
		class OpaqueClassImpl;
		class OpaqueClassPrivateImpl;

		template <typename T>
		class OpaqueClassExport;
	}

	template <typename T = void>
	class OpaqueClassPrivate;

	template <>
	class OpaqueClassPrivate<void>
	{
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueClassPrivateImpl;

		public:
			static OpaqueClass symbolic_type();

			OpaqueClassPrivate(const OpaqueClassPrivate& other) = default;
			OpaqueClassPrivate(OpaqueClassPrivate&& other) = default;
			explicit OpaqueClassPrivate(std::shared_ptr<Opaque> other);

			~OpaqueClassPrivate();

			operator std::shared_ptr<Opaque>() const;
			operator Object() const;

			OpaqueClassPrivate& operator =(const OpaqueClassPrivate& other) = default;
			OpaqueClassPrivate& operator =(OpaqueClassPrivate&& other) = default;

			bool operator ==(const OpaqueClassPrivate& rhs) const;
			bool operator !=(const OpaqueClassPrivate& rhs) const;

			size_t hash_code() const;

			OpaqueClass GetObject() const;
			OpaqueConstructorFunc CreateOpaqueConstructorFunc(OpaqueConstructorFuncData data);
			OpaqueConstructorFunc CreateOpaqueConstructorFunc(ConstructorInfo info, Function implementation);
			void ConstructBase(BaseConstructor baseConstructor, OpaqueStub stub);
		private:
			std::shared_ptr<detail::OpaqueClassPrivateImpl> mImpl;

			OpaqueClassPrivate(std::shared_ptr<detail::OpaqueClassPrivateImpl> impl);

			operator std::shared_ptr<detail::OpaqueClassPrivateImpl>() const;
	};

	inline bool OpaqueClassPrivate<void>::operator ==(const OpaqueClassPrivate& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueClassPrivate<void>::operator !=(const OpaqueClassPrivate& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t OpaqueClassPrivate<void>::hash_code() const
	{
		return std::hash<std::shared_ptr<detail::OpaqueClassPrivateImpl>>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueClassPrivate<void>>
	{
		inline size_t operator ()(const Kros::Core::OpaqueClassPrivate<void>& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>

#endif
