#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassManager_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassManager_hpp

#include <iostream>
#include <cupl/registries/registration.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "OpaqueClassAdaptor.hpp"

namespace Kros::Core::detail
{
	class OpaqueManagerImpl;

	class OpaqueClassManager
	{
		friend OpaqueManagerImpl;

		public:
			template <typename T>
			static cupl::registration<OpaqueClass> Register()
			{
				return Register(T::symbolic_type(), std::make_unique<OpaqueClassAdaptorImpl<T>>());
			}
		private:
			static cupl::registration<OpaqueClass> Register(OpaqueClass class_, std::unique_ptr<OpaqueClassAdaptor> adaptor);

			static std::shared_ptr<Opaque> Use(OpaqueAccess access);

			static std::shared_ptr<Opaque> TryUseAdaptor(const OpaqueClass& class_, OpaqueAccess& access);
			static std::shared_ptr<Opaque> TryUseDerivedAdaptor(const OpaqueClass& class_, OpaqueAccess& access);
			static std::shared_ptr<Opaque> TryUseDerivedNearestAdaptor(const OpaqueClass& class_, OpaqueAccess& access);
	};
}

#endif
