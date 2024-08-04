#ifndef Kros_Core_Runtimes_RuntimeSetup_hpp
#define Kros_Core_Runtimes_RuntimeSetup_hpp

#include <Kros/Utils/cloneable.hpp>

namespace Kros::Core
{
	class RuntimeSetup :
		public Utils::cloneable<RuntimeSetup>
	{
		public:
			virtual ~RuntimeSetup() = default;
	};
}

#endif
