/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Core_Symbolic_Standard_Opaques_hpp
#define Kros_Core_Symbolic_Standard_Opaques_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace Opaque
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace OpaqueStub
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace OpaqueClass
		{
			Core::Subsymbol symbol();
			Core::OpaqueClass value();

			namespace Info { Core::Subsymbol symbol(); }
			namespace CreateWith { Core::Subsymbol symbol(); }
		}

		namespace OpaqueClassInfo
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace DirectBases { Core::Subsymbol symbol(); }
			namespace DirectOpaqueBases { Core::Subsymbol symbol(); }
			namespace DirectConceptBases { Core::Subsymbol symbol(); }
		}

		namespace OpaqueClassInit
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Initializer { Core::Subsymbol symbol(); }
			namespace StandardConstructorFunction { Core::Subsymbol symbol(); }
			namespace Destructor { Core::Subsymbol symbol(); }
		}

		namespace OpaqueClassCreation
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Info { Core::Subsymbol symbol(); }
			namespace ClassInitializer { Core::Subsymbol symbol(); }
		}

		namespace OpaqueProcFunc
		{
			Core::Subsymbol symbol();
			Core::OpaqueClass value();
		}

		namespace OpaqueProc
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Function { Core::Subsymbol symbol(); }
			namespace Argument { Core::Subsymbol symbol(); }
		}

		namespace Constructor
		{
			Core::Subsymbol symbol();

			namespace ConstructedClass { Core::Subsymbol symbol(); }
			namespace Info { Core::Subsymbol symbol(); }
		}

		namespace ConcreteConstructor
		{
			Core::Subsymbol symbol();

			namespace Create { Core::Subsymbol symbol(); }
		}

		namespace ConstructorInfo
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace IsBase { Core::Subsymbol symbol(); }
			namespace IsConcrete { Core::Subsymbol symbol(); }
		}

		namespace OpaqueConstructorFunc
		{
			Core::Subsymbol symbol();
			Core::OpaqueClass value();
		}

		namespace OpaqueConstructorFuncData
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Implementation { Core::Subsymbol symbol(); }
		}

		namespace OpaqueConstructor
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Function { Core::Subsymbol symbol(); }
			namespace Argument { Core::Subsymbol symbol(); }
		}
	}
}

#endif
