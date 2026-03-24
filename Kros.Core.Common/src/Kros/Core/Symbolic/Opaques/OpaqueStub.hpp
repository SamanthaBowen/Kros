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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueStub_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueStub_hpp

#include <cstddef>
#include <memory>
#include <string>
#include "OpaqueId.hpp"

namespace Kros::Core
{
	class AppInstance;
	class Opaque;
	class OpaqueClass;

	namespace detail
	{
		class OpaqueManager;
		class OpaqueManagerImpl;
		class OpaqueClassImpl;
		class OpaqueClassPrivateImpl;
		class OpaqueStubImpl;
	}

	class OpaqueStub
	{
		friend AppInstance;
		friend Opaque;
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueClassPrivateImpl;
		friend detail::OpaqueManager;
		friend detail::OpaqueManagerImpl;
		friend detail::OpaqueStubImpl;

		public:
			OpaqueStub(const OpaqueStub& other) = default;
			OpaqueStub(OpaqueStub&& other) = default;

			~OpaqueStub();

			OpaqueStub& operator =(const OpaqueStub& other) = default;
			OpaqueStub& operator =(OpaqueStub&& other) = default;

			bool operator ==(const OpaqueStub& rhs) const;
			bool operator !=(const OpaqueStub& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		private:
			std::shared_ptr<detail::OpaqueStubImpl> mImpl;

			OpaqueStub(std::shared_ptr<detail::OpaqueStubImpl> impl);

			operator std::shared_ptr<detail::OpaqueStubImpl>() const&;
			operator std::shared_ptr<detail::OpaqueStubImpl>() &&;
	};

	inline OpaqueStub::OpaqueStub(std::shared_ptr<detail::OpaqueStubImpl> impl) :
		mImpl(std::move(impl))
	{
	}

	inline OpaqueStub::operator std::shared_ptr<detail::OpaqueStubImpl>() const&
	{
		return mImpl;
	}

	inline OpaqueStub::operator std::shared_ptr<detail::OpaqueStubImpl>() &&
	{
		return std::move(mImpl);
	}

	inline bool OpaqueStub::operator ==(const OpaqueStub& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueStub::operator !=(const OpaqueStub& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t OpaqueStub::hash_code() const
	{
		return std::hash<std::shared_ptr<detail::OpaqueStubImpl>>()(mImpl);
	}
}

#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp>

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueStub>
	{
		inline size_t operator ()(const Kros::Core::OpaqueStub& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
