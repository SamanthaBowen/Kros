#ifndef Unicorn_Core_Expressive_Common_Standard_hpp
#define Unicorn_Core_Expressive_Common_Standard_hpp

#include <memory>

#include "detail/DeclarationMacros.hpp"
#include "Unicorn/Core/Symbolic/Interface.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Access.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Apply.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Root.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Literal.hpp"

// Brought to you by https://www.uuidgenerator.net/.
// a3cf831c-a069-46ca-b2ec-d25182f8ee6f
#define UNICORN_CORE_SYMBOLIC_COMMON_STANDARD_INTERFACE_UUID \
	{ 0xa3, 0xcf, 0x83, 0x1c, 0xa0, 0x69, 0x46, 0xca, 0xb2, 0xec, 0xd2, 0x51, 0x82, 0xf8, 0xee, 0x6f }

#define UNICORN_CORE_SYMBOLIC_COMMON_STANDARD_INTERFACE_RDN "u.Standard"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Common
{
	DECLARE_INTERFACE(Standard)
	{
		DECLARE_SYMBOL(Accesslevel);

		namespace Accesslevel
		{
			DECLARE_SYMBOL(Private);
			DECLARE_SYMBOL(ProtectedDomain);
			DECLARE_SYMBOL(StrictProtectedDomain);
		}

		DECLARE_GLOBAL_NAMESPACE(Standard, Object)
		{
			DECLARE_FIELD(Class);

			DECLARE_GLOBAL_BINARY_OPERATOR(Object, Equals);
			DECLARE_GLOBAL_BINARY_OPERATOR(Object, Is);

			DECLARE_FIELD(Convert);
			DECLARE_FIELD(ConvertWith);
		}

		DECLARE_GLOBAL_MEMBER(Standard, Namespace);

		DECLARE_GLOBAL_NAMESPACE(Standard, Type)
		{
			DECLARE_FIELD(Instance);
			DECLARE_FIELD(InstanceWith);
			DECLARE_FIELD(Construct);
			DECLARE_FIELD(ConstructWith);
		}

		DECLARE_GLOBAL_NAMESPACE(Standard, Class)
		{
			DECLARE_FIELD(Bases);
		}

		DECLARE_GLOBAL_NAMESPACE(Standard, Function)
		{
			inline Expressions::Apply Apply(Expressions::Expression &&parameterType, Expressions::Expression &&resultType)
			{
				return
					Expressions::Apply
					(
						Expressions::Apply
						(
							expression(),
							std::move(parameterType)
						),
						std::move(resultType)
					);
			}
		}

		DECLARE_GLOBAL_NAMESPACE(Standard, Procedure)
		{
			inline Expressions::Apply Apply(Expressions::Expression &&resultType)
			{
				return Expressions::Apply(expression(), std::move(resultType));
			}
		}
	}
}
}
}
}

#include "detail/Standard.Primitives.hpp"
#include "detail/Standard.Misc.hpp"

#endif
