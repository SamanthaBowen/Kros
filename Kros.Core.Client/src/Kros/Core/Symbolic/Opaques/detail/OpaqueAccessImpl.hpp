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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueAccessImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueAccessImpl_hpp

#include <Kros/Core/Symbolic/Opaques/OpaqueStub.hpp>

namespace Kros::Core::detail
{
	class OpaqueManagerImpl;
	class OpaqueClassImpl;

	class OpaqueAccessImpl
	{
		friend OpaqueManagerImpl;
		friend OpaqueClassImpl;

		public:
			OpaqueAccessImpl(const OpaqueAccessImpl& other) = delete;
			OpaqueAccessImpl(OpaqueAccessImpl&& other);

			~OpaqueAccessImpl();

			OpaqueStub GetStub() const;

			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		private:
			OpaqueStub mStub;

			OpaqueAccessImpl(OpaqueStub stub);
	};

	inline OpaqueAccessImpl::OpaqueAccessImpl(OpaqueStub stub) :
		mStub(std::move(stub))
	{
	}

	inline OpaqueStub OpaqueAccessImpl::GetStub() const
	{
		return mStub;
	}

	inline OpaqueId OpaqueAccessImpl::GetId() const
	{
		return mStub.GetId();
	}

	inline const OpaqueClass& OpaqueAccessImpl::GetClass() const
	{
		return mStub.GetClass();
	}
}

#endif
