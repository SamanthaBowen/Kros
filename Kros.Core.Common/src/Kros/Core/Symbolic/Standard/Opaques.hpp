#ifndef Kros_Core_Symbolic_Standard_Opaques_hpp
#define Kros_Core_Symbolic_Standard_Opaques_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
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
			namespace CreateWith { Subsymbol symbol(); }
		}

		namespace OpaqueClassInfo
		{
			Subsymbol symbol();
			Core::FiatDataClass value();

			namespace DirectBases { Subsymbol symbol(); }
		}

		namespace OpaqueClassInit
		{
			Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Initializer { Subsymbol symbol(); }
			namespace StandardConstructorFunction { Subsymbol symbol(); }
			namespace Destructor { Subsymbol symbol(); }
		}

		namespace OpaqueClassCreation
		{
			Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Info { Subsymbol symbol(); }
			namespace ClassInitializer { Subsymbol symbol(); }
		}

		namespace OpaqueProcFunc
		{
			Subsymbol symbol();
			Core::OpaqueClass value();
		}

		namespace OpaqueProc
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Constructor
		{
			Subsymbol symbol();

			namespace ConstructedClass { Subsymbol symbol(); }
			namespace Info { Subsymbol symbol(); }
		}

		namespace ConcreteConstructor
		{
			Subsymbol symbol();

			namespace Create { Subsymbol symbol(); }
		}

		namespace ConstructorInfo
		{
			Subsymbol symbol();
			Core::FiatDataClass value();

			namespace IsBase { Subsymbol symbol(); }
			namespace IsConcrete { Subsymbol symbol(); }
		}

		namespace OpaqueConstructorFunc
		{
			Subsymbol symbol();
			Core::OpaqueClass value();
		}

		namespace OpaqueConstructorFuncData
		{
			Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Implementation { Subsymbol symbol(); }
		}

		namespace OpaqueConstructor
		{
			Subsymbol symbol();
			Core::FiatDataClass value();
		}
	}
}

#endif
