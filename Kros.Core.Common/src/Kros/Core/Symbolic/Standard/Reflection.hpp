#ifndef Kros_Core_Symbolic_Standard_Reflection_hpp
#define Kros_Core_Symbolic_Standard_Reflection_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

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

			namespace Container { Core::Subsymbol symbol(); }
			namespace Field { Core::Subsymbol symbol(); }
		}

		namespace Apply
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Function { Core::Subsymbol symbol(); }
			namespace Argument { Core::Subsymbol symbol(); }
		}

		namespace Invoke
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Procedure { Core::Subsymbol symbol(); }
		}

		namespace Literal
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Value { Core::Subsymbol symbol(); }
		}

		namespace Placeholder
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Identifier { Core::Subsymbol symbol(); }
		}

		namespace ComposeLambda
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Parameter { Core::Subsymbol symbol(); }
			namespace Body { Core::Subsymbol symbol(); }
		}

		namespace ComposeList
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Items { Core::Subsymbol symbol(); }
		}

		namespace ComposeStruct
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace MemberOverrides { Core::Subsymbol symbol(); }
		}
	}
}

#endif
