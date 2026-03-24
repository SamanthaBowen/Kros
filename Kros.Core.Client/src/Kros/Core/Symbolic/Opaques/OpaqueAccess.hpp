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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueAccess_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueAccess_hpp

#include <memory>

#include <Kros/Core/Symbolic/Opaques/OpaqueId.hpp>

namespace Kros::Core
{
	class Opaque;
	class OpaqueClass;
	class OpaqueStub;

	namespace detail
	{
		class OpaqueAccessImpl;
		class OpaqueClassImpl;
		class OpaqueManager;
		class OpaqueManagerImpl;
	}

	class OpaqueAccess
	{
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueManager;
		friend detail::OpaqueManagerImpl;

		public:
			OpaqueAccess(const OpaqueAccess& other) = default;
			OpaqueAccess(OpaqueAccess&& other) = default;

			OpaqueAccess(const std::shared_ptr<Opaque>& other);
			OpaqueAccess(Opaque* other);

			~OpaqueAccess();

			OpaqueAccess& operator =(const OpaqueAccess& other) = default;
			OpaqueAccess& operator =(OpaqueAccess&& other) = default;

			bool operator ==(const OpaqueAccess& rhs) const;
			bool operator !=(const OpaqueAccess& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			OpaqueStub GetStub() const;
			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;

			template <typename T = Opaque>
			std::shared_ptr<T> GetOpaque() const;
		private:
			std::shared_ptr<detail::OpaqueAccessImpl> mImpl;

			OpaqueAccess(std::shared_ptr<detail::OpaqueAccessImpl> impl);

			operator std::shared_ptr<detail::OpaqueAccessImpl>() const&;
			operator std::shared_ptr<detail::OpaqueAccessImpl>() &&;

			std::shared_ptr<Opaque> GetOpaqueImpl() const;
	};

	inline OpaqueAccess::OpaqueAccess(std::shared_ptr<detail::OpaqueAccessImpl> impl) :
		mImpl(std::move(impl))
	{
	}

	inline OpaqueAccess::operator std::shared_ptr<detail::OpaqueAccessImpl>() const&
	{
		return mImpl;
	}

	inline OpaqueAccess::operator std::shared_ptr<detail::OpaqueAccessImpl>() &&
	{
		return std::move(mImpl);
	}

	inline bool OpaqueAccess::operator ==(const OpaqueAccess& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool OpaqueAccess::operator !=(const OpaqueAccess& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t OpaqueAccess::hash_code() const
	{
		return std::hash<std::shared_ptr<detail::OpaqueAccessImpl>>()(mImpl);
	}

	template <typename T>
	std::shared_ptr<T> OpaqueAccess::GetOpaque() const
	{
		return std::static_pointer_cast<T>(GetOpaqueImpl());
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueAccess>
	{
		inline size_t operator ()(const Kros::Core::OpaqueAccess& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueStub.hpp>

#endif
