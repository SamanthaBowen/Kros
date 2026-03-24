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

#include "Context.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Symbolic/Function.hpp>
#include <Kros/Core/Symbolic/Procedure.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>
#include <Kros/Core/Symbolic/Struct.hpp>
#include <Kros/Core/Symbolic/Expressions/Access.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/detail/ThisRuntime.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassManager.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassImpl.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueProcFuncImpl.hpp"

using namespace std;
using namespace cupl;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	auto gOpaqueClassRegistration = OpaqueClassManager::Register<Context>();

	struct EarliestOpaqueClassRegistrations
	{
		registration<class OpaqueClass> OpaqueClass =
			OpaqueClassManager::Register<OpaqueClassImpl>();
		//registration<class OpaqueClass> OpaqueProcFunc =
		//	OpaqueClassManager::Register<OpaqueProcFuncImpl>();
	};
}

Symbol Context::symbol()
{
	return detail::symbols::Context::symbol();
}

OpaqueClass Context::symbolic_type()
{
	static const OpaqueClass gSymbolicType =
		object_cast<OpaqueClass>(ThisContext::Evaluate(Access { (Expression)Literal { RootObject() }, symbol() }));

	return gSymbolicType;
}

shared_ptr<Context> Context::GetCurrent()
{
	return ThisRuntime::detail::GetCurrentContext();
}

Context::Context(OpaqueAccess access) :
	Opaque(move(access)),
	mAppInstance
	(
		object_cast<shared_ptr<AppInstance>>
		(
			ThisContext::Evaluate(Access { (Expression)Literal { (Object)this }, symbols::Context::AppInstance::symbol() })
		)
	),
	mDomain
	(
		object_cast<shared_ptr<Domain>>
		(
			ThisContext::Evaluate(Access { (Expression)Literal { (Object)this }, symbols::Context::Domain::symbol() })
		)
	)
{
}

shared_ptr<AppInstance> Context::GetAppInstance()
{
	return mAppInstance;
}

shared_ptr<Domain> Context::GetDomain()
{
	return mDomain;
}

Object ThisContext::Evaluate(const Expression& expression)
{
	static const EarliestOpaqueClassRegistrations gEarliestOpaqueClassRegistrations;

	struct Visitor
	{
		Object Evaluate(const Expression& expression) const
		{
			return visit(*this, expression);
		}

		Object operator ()(const Access& expression) const
		{
			auto container = Evaluate(*expression.Container);

			const auto& field = expression.Field;
			const auto interfaceDefintion =
				ThisDomain::TryGetInterfaceDefinition(field.GetInterface());

			if (!interfaceDefintion)
				throw logic_error("Interface not defined.");

			// TODO: Distinguish between canonical builtin and struct member override.
			if (const auto fieldDefintion = interfaceDefintion->GetSymbolDefinition(field).FieldDefinition)
			{
				return
					Evaluate
					(
						Apply
						{
							Expression(Literal { *fieldDefintion }),
							Expression(Literal { container })
						}
					);
			}
			else if (container.mData.HasMemberOverride(field))
				return container.mData.GetMemberOverride(field);
			else
				throw logic_error("Field \"" + field.to_string() + "\" not defined for given object.");
		}

		Object operator ()(const Apply& expression) const
		{
			auto func = object_cast<Function>(Evaluate(*expression.Function));
			auto argument = Evaluate(*expression.Argument);

			return func.Apply(argument);
		}

		Object operator ()(const Invoke& expression) const
		{
			auto procedure = object_cast<Procedure>(Evaluate(*expression.Procedure));

			return procedure.Invoke();
		}

		Object operator ()(const Literal& expression) const
		{
			return expression.Value;
		}

		Object operator ()(const Placeholder& expression) const
		{
			throw invalid_argument("Can not evaluate a placeholder.");
		}

		Object operator ()(const ComposeLambda& expression) const
		{
			return Lambda(expression.Parameter, *expression.Body);
		}

		Object operator ()(const ComposeList& expression) const
		{
			vector<Object> items;
			items.reserve(expression.Items.size());

			for (const auto& item : expression.Items)
				items.push_back(Evaluate(*item));

			return items;
		}

		Object operator ()(const ComposeStruct& expression) const
		{
			map<Symbol, Object> memberOverrides;

			for (const auto& memberOverride : expression.MemberOverrides)
				memberOverrides.emplace(memberOverride.first, Evaluate(*memberOverride.second));

			return Struct { memberOverrides };
		}
	};

	return Visitor { }.Evaluate(expression);
}
