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

#include <Kros/Core/Symbolic/Opaques/OpaqueId.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp>

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueStubImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueStubImpl_hpp

#include <variant>

#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>

namespace Kros::Core
{
	class AppInstance;
	class Runtime;
	class Opaque;
	class OpaqueConstructor;
	class OpaqueConcreteConstructor;
}

namespace Kros::Core::detail
{
	class OpaqueClassImpl;
	class OpaqueClassPrivateImpl;
	class OpaqueManager;

	class OpaqueStubImpl :
		public std::enable_shared_from_this<OpaqueStubImpl>
	{
		friend AppInstance;
		friend Runtime;
		friend Opaque;
		friend OpaqueClassImpl;
		friend OpaqueClassPrivateImpl;
		friend OpaqueManager;

		public:
			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;

			~OpaqueStubImpl();
		private:
			struct CreatingStateImpl;
			struct DestructingStateImpl;
			struct ProvidedStateImpl;

			struct CreatingState { CreatingState(); std::unique_ptr<CreatingStateImpl> Impl; };
			struct DestructingState { DestructingState(); std::unique_ptr<DestructingStateImpl> Impl; };
			struct ProvidedState { ProvidedState(std::function<OpaqueAccess (OpaqueStub)> useProvision, std::function<void (OpaqueStub)> releaseProvision); std::unique_ptr<ProvidedStateImpl> Impl; };

			static OpaqueStub Get(OpaqueId id);

			OpaqueId mId;
			OpaqueClass mClass;
			std::variant<CreatingState, DestructingState, ProvidedState> mState;

			OpaqueStubImpl(OpaqueClass class_);
			OpaqueStubImpl(Opaque::uninitialized_class_t class_);
			OpaqueStubImpl(OpaqueClass class_, std::function<OpaqueAccess (OpaqueStub)> useProvision, std::function<void (OpaqueStub)> releaseProvision);

			bool GetIsConstructed(OpaqueClass class_) const;
			void Construct(OpaqueConcreteConstructor constructor);
			void ConstructBase(OpaqueConstructor constructor);

			OpaqueConstructor GetConstructor(OpaqueClass class_) const;

			template <typename T>
			OpaqueConstructor GetConstructor(OpaqueClass class_) const;

			bool GetIsInitialized() const;
			bool GetIsInitialized(OpaqueClass class_) const;
			void Initialize(std::shared_ptr<Opaque> constructed);

			void ReleaseOpaque();
			void Destruct();

			// Provided
			bool GetIsProvidable() const;
			bool GetIsProvisionUsed() const;
			OpaqueAccess UseProvision();
			void ReleaseProvision();
			void Unprovide();
	};

	inline OpaqueId OpaqueStubImpl::GetId() const
	{
		return mId;
	}
}

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructor.hpp>

namespace Kros::Core::detail
{
	template <typename T>
	inline OpaqueConstructor OpaqueStubImpl::GetConstructor(OpaqueClass class_) const
	{
		return GetConstructor(T::symbolic_type());
	}
}

#endif
