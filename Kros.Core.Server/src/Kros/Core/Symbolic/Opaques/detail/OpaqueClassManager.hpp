#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassManager_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassManager_hpp

#include <iostream>
#include <Kros/Utils/registration.hpp>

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
			static Utils::registration<OpaqueClass> Register(OpaqueClass class_)
			{
				return Register(std::move(class_), std::make_unique<OpaqueClassAdaptorImpl<T>>());
			}
		private:
			static Utils::registration<OpaqueClass> Register(OpaqueClass class_, std::unique_ptr<OpaqueClassAdaptor> adaptor);

			static std::shared_ptr<Opaque> Construct(OpaqueConcreteConstructor constructor);
	};
}

#endif
