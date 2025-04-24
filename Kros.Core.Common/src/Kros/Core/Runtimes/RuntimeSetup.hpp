#ifndef Kros_Core_Runtimes_RuntimeSetup_hpp
#define Kros_Core_Runtimes_RuntimeSetup_hpp

#include <Kros/Utils/cloneable.hpp>

#include "Kros/Core/Symbolic/ConceptClass.hpp"

namespace Kros::Core
{
	class RuntimeSetup :
		public Utils::cloneable<RuntimeSetup>
	{
		public:
			using direct_bases = std::tuple<>;

			static Symbol symbol();
			static ConceptClass symbolic_type();

			virtual ~RuntimeSetup() = default;
	};
}

#endif
