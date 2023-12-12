#ifndef Kros_Core_Symbolic_Standard_Standard_hpp
#define Kros_Core_Symbolic_Standard_Standard_hpp

#include "Kros/Core/Symbolic/Interface.hpp"
#include "Kros/Core/Symbolic/InterfaceDefinition.hpp"
#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/OpaqueClass.hpp"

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

		namespace OpaqueProc
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Opaque
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace OpaqueStub
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace OpaqueClass
		{
			Subsymbol symbol();
			Core::OpaqueClass value();

			namespace Info { Subsymbol symbol(); }
		}

		namespace OpaqueClassInfo
		{
			Subsymbol symbol();
			Core::FiatDataClass value();

			namespace AsStruct { Subsymbol symbol(); }
			namespace DirectBases { Subsymbol symbol(); }
		}

		namespace OpaqueProcFunc
		{
			Subsymbol symbol();
			Core::OpaqueClass value();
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

#include "Collections.hpp"
#include "Structures.hpp"
#include "Reflection.hpp"

#endif
