#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassManager_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassManager_hpp

#include <iostream>
#include <cupl/registries/registration.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "OpaqueClassAdaptor.hpp"

namespace Kros::Core::detail
{
	class OpaqueManager;

	class OpaqueClassManager
	{
		friend OpaqueManager;

		public:
			template <typename T>
			static cupl::registration<OpaqueClass> Register(OpaqueClass class_)
			{
				return Register(std::move(class_), std::make_unique<OpaqueClassAdaptorImpl<T>>());
			}
		private:
			static cupl::registration<OpaqueClass> Register(OpaqueClass class_, std::unique_ptr<OpaqueClassAdaptor> adaptor);

			static std::shared_ptr<Opaque> Construct(OpaqueConcreteConstructor constructor);

			static std::shared_ptr<Opaque> TryConstructAdaptor(const OpaqueClass& class_, const OpaqueConcreteConstructor& constructor);
			static std::shared_ptr<Opaque> TryConstructDerivedAdaptor(const OpaqueClass& class_, const OpaqueConcreteConstructor& constructor);
			static std::shared_ptr<Opaque> TryConstructDerivedNearestAdaptor(const OpaqueClass& class_, const OpaqueConcreteConstructor& constructor);
	};
}

#endif
