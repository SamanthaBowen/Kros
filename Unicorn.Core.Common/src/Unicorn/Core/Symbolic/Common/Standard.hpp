#ifndef Unicorn_Core_Expressive_Common_Standard_hpp
#define Unicorn_Core_Expressive_Common_Standard_hpp

#include <memory>

#include "detail/DeclarationMacros.hpp"
#include "Unicorn/Core/Symbolic/Interface.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"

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
	namespace Expressions
	{
		class Expression;
		class Access;
		class Apply;
	}

	namespace Common
	{
		DECLARE_INTERFACE_WITHOUT_INLINE_EXPRESSION(Standard)
		{
			DECLARE_SYMBOL(Accesslevel);

			namespace Accesslevel
			{
				DECLARE_SYMBOL(Private);
				DECLARE_SYMBOL(ProtectedDomain);
				DECLARE_SYMBOL(StrictProtectedDomain);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Object)
			{
				DECLARE_FIELD(Class);

				DECLARE_GLOBAL_BINARY_OPERATOR_WITHOUT_INLINES(Object, Equals);
				DECLARE_GLOBAL_BINARY_OPERATOR_WITHOUT_INLINES(Object, Is);

				DECLARE_FIELD(Convert);
				DECLARE_FIELD(ConvertWith);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Namespace)
			{
				DECLARE_FIELD(Identifier);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Type)
			{
				DECLARE_FIELD(Instance);
				DECLARE_FIELD(InstanceWith);
				DECLARE_FIELD(Construct);
				DECLARE_FIELD(ConstructWith);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Class)
			{
				DECLARE_FIELD(Bases);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Function)
			{
				Expressions::Apply Apply(Expressions::Expression &&parameterType, Expressions::Expression &&resultType);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Procedure)
			{
				Expressions::Apply Apply(Expressions::Expression &&resultType);
			}

			DECLARE_GLOBAL_MEMBER_WITHOUT_INLINE_EXPRESSION(Standard, Unit);
			DECLARE_GLOBAL_MEMBER_WITHOUT_INLINE_EXPRESSION(Standard, Bool);
			DECLARE_GLOBAL_MEMBER_WITHOUT_INLINE_EXPRESSION(Standard, Number);
			DECLARE_GLOBAL_MEMBER_WITHOUT_INLINE_EXPRESSION(Standard, Integer);
			DECLARE_GLOBAL_MEMBER_WITHOUT_INLINE_EXPRESSION(Standard, UInteger);
			DECLARE_GLOBAL_MEMBER_WITHOUT_INLINE_EXPRESSION(Standard, Floating);

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Int)
			{
				DECLARE_SYMBOL(Bits);

				Expressions::Apply Apply(size_t bits);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, UInt)
			{
				DECLARE_SYMBOL(Bits);

				Expressions::Apply Apply(size_t bits);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Float)
			{
				DECLARE_SYMBOL(Bits);

				Expressions::Apply Apply(size_t bits);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Entry)
			{
				DECLARE_SYMBOL(KeyElement);
				DECLARE_SYMBOL(ValueElement);

				Expressions::Apply Apply(Expressions::Expression &&keyElement, Expressions::Expression &&valueElement);

				DECLARE_FIELD(Key);
				DECLARE_FIELD(Value);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Struct)
			{
				DECLARE_SYMBOL(Members);

				Expressions::Apply Apply(Expressions::Expression &&members);
			}

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Union)
			{
				Expressions::Apply Apply();
			}

			DECLARE_GLOBAL_MEMBER_WITHOUT_INLINE_EXPRESSION(Standard, Null);

			DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(Standard, Nullable)
			{
				Expressions::Apply ApplyUnionOfNone();
				Expressions::Apply Apply(Expressions::Expression &&elementType);
			}
		}
	}
}
}
}

#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Access.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Apply.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Root.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Literal.hpp"

#include "detail/Standard.Misc.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Common
{
	DEFINE_INTERFACE_EXPRESSION(Standard);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Object);
		DEFINE_GLOBAL_BINARY_OPERATOR_INLINES(Standard::Object, Equals);
		DEFINE_GLOBAL_BINARY_OPERATOR_INLINES(Standard::Object, Is);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Namespace);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Type);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Class);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Function);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Procedure);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Unit);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Bool);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Integer);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, UInteger);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Floating);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Int);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, UInt);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Float);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Entry);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Struct);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Union);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Null);
	DEFINE_GLOBAL_MEMBER_EXPRESSION(Standard, Nullable);

	namespace Standard
	{
		inline Expressions::Apply Function::Apply(Expressions::Expression &&parameterType, Expressions::Expression &&resultType)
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

		inline Expressions::Apply Procedure::Apply(Expressions::Expression &&resultType)
		{
			return Expressions::Apply(expression(), std::move(resultType));
		}

		inline Expressions::Apply Int::Apply(size_t bits)
		{
			return Expressions::Apply(expression(), Expressions::Literal(bits));
		}

		inline Expressions::Apply UInt::Apply(size_t bits)
		{
			return Expressions::Apply(expression(), Expressions::Literal(bits));
		}

		inline Expressions::Apply Float::Apply(size_t bits)
		{
			return Expressions::Apply(expression(), Expressions::Literal(bits));
		}

		inline Expressions::Apply Entry::Apply(Expressions::Expression &&keyElement, Expressions::Expression &&valueElement)
		{
			return
				Expressions::Apply
				(
					Expressions::Apply
					(
						expression(),
						std::move(keyElement)
					),
					std::move(valueElement)
				);
		}

		inline Expressions::Apply Struct::Apply(Expressions::Expression &&members)
		{
			return
				Expressions::Apply
				(
					expression(),
					std::move(members)
				);
		}

		inline Expressions::Apply Union::Apply()
		{
			return
			Expressions::Apply
			(
				expression(),
				Expressions::Literal(std::set<std::monostate>())
			);
		}

		inline Expressions::Apply Nullable::ApplyUnionOfNone()
		{
			return Apply(Union::Apply());
		}

		inline Expressions::Apply Nullable::Apply(Expressions::Expression &&elementType)
		{
			return
				Expressions::Apply
				(
					expression(),
					std::move(elementType)
				);
		}
	}
}
}
}
}

#endif
