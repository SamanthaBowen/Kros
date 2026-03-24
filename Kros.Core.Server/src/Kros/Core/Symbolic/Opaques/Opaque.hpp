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

#ifndef Kros_Core_Symbolic_Opaques_Opaque_hpp
#define Kros_Core_Symbolic_Opaques_Opaque_hpp

#include <memory>

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueStub.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueAccessImpl.hpp>

namespace Kros::Core
{
	class OpaqueConcreteConstructor;

	namespace detail
	{
		class OpaqueClassImpl;
		class OpaqueStubImpl;
		class OpaqueManager;
		class OpaqueProcFuncImpl;
	}

	struct DeferredOpaqueInitialization_t {};
	inline constexpr DeferredOpaqueInitialization_t DeferredOpaqueInitialization = DeferredOpaqueInitialization_t();

	class Opaque :
		public std::enable_shared_from_this<Opaque>
	{
		friend detail::OpaqueClassImpl;
		friend detail::OpaqueStubImpl;
		friend detail::OpaqueManager;
		friend detail::OpaqueProcFuncImpl;

		public:
			Opaque(const Opaque&) = delete;

			virtual ~Opaque();

			OpaqueAccess GetAccess();
			OpaqueStub GetStub();

			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		protected:
			Opaque(OpaqueClass class_);
			Opaque(OpaqueClass class_, DeferredOpaqueInitialization_t);
			Opaque(OpaqueConcreteConstructor constructor);
		private:
			static struct uninitialized_class_t {} uninitialized_class;

			static Opaque* Get(OpaqueId id);

			OpaqueStub mStub;

			Opaque(uninitialized_class_t class_);
			Opaque(OpaqueStub stub);

			void Initialize();
	};

	inline OpaqueAccess Opaque::GetAccess()
	{
		return std::shared_ptr<detail::OpaqueAccessImpl>(shared_from_this());
	}

	inline OpaqueStub Opaque::GetStub()
	{
		return mStub;
	}
}

#endif
