#ifndef Kros_Core_Symbolic_Standard_Reflection_hpp
#define Kros_Core_Symbolic_Standard_Reflection_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace Symbol
		{
			Core::Subsymbol symbol();
		}

		namespace Interface
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Subsymbol
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace InterfaceDefinition
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace SymbolDefinition
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Access
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Apply
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Invoke
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Literal
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Placeholder
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace ComposeLambda
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace ComposeList
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace ComposeStruct
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}
	}
}

#endif
