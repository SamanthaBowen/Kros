#ifndef Kros_Core_System_hpp
#define Kros_Core_System_hpp

#include "Domain.hpp"

namespace Kros::Core
{
	class System :
		public Domain
	{
		public:
			System();
		private:
			Utils::registration<Interface> mInterfaceRegistrationStandard;
			Utils::registration<Interface> mInterfaceRegistrationKrosCore;
	};
};

#endif
