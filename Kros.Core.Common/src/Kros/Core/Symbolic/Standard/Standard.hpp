#ifndef Kros_Core_Symbolic_Standard_Standard_hpp
#define Kros_Core_Symbolic_Standard_Standard_hpp

#include "Kros/Core/Symbolic/Interface.hpp"
#include "Kros/Core/Symbolic/InterfaceDefinition.hpp"
#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		Interface interface();
		InterfaceDefinition definition();

		namespace Object
		{
			Subsymbol symbol();

			Subsymbol symbolof_is();
		}

		namespace DataClass
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace FiatConceptClass
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace FiatDataClass
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Void
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Bool
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Integer
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Lambda
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace IntrinsicFunc
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace ReturnProc
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace RootObject
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Nullable
		{
			Subsymbol symbol();

			namespace OfNever
			{
				Core::FiatDataClass value();
			}
		}
	}
}

#include "AccessLevels.hpp"
#include "Collections.hpp"
#include "Opaques.hpp"
#include "Reflection.hpp"
#include "Structures.hpp"

#endif
