#ifndef Kros_Core_Symbolic_Standard_Standard_hpp
#define Kros_Core_Symbolic_Standard_Standard_hpp

#include "Kros/Core/Symbolic/Interface.hpp"
#include "Kros/Core/Symbolic/InterfaceDefinition.hpp"
#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/FiatConceptClass.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		Core::Interface interface();
		Core::InterfaceDefinition definition();

		namespace Object
		{
			Core::Subsymbol symbol();

			Core::Subsymbol symbolof_is();
		}

		namespace Bool
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Integer
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}
	}
}

#include "AccessLevels.hpp"
#include "Collections.hpp"
#include "Enums.hpp"
#include "Functions.hpp"
#include "Misc.hpp"
#include "Opaques.hpp"
#include "Reflection.hpp"
#include "Resources.hpp"
#include "Structures.hpp"
#include "Text.hpp"
#include "Types.hpp"

#endif
