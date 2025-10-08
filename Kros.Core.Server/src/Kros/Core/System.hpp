#ifndef Kros_Core_System_hpp
#define Kros_Core_System_hpp

#include "Domain.hpp"
#include "Tasks/Service.hpp"
#include "Tasks/Intents.hpp"

namespace Kros::Core
{
	class System :
		public Domain, public Service
	{
		public:
			using direct_bases = std::tuple<Domain, Service>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			System(Intents::ActivateSystemIntent intent);
		private:
			Utils::registration<Interface> mInterfaceRegistrationStandard;
			Utils::registration<Interface> mInterfaceRegistrationKrosCore;
	};
};

#endif
