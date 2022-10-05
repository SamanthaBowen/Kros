#include "Context.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Symbolic/Function.hpp>
#include <Kros/Core/Symbolic/Procedure.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>
#include <Kros/Core/Symbolic/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/Expressions/Access.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

#include "Kros/Core/detail/Channel.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueFactoryManager.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueClassImpl.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueProcFuncImpl.hpp"

#include "Domain.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	auto gOpaqueClassRegistration = OpaqueFactoryManager::RegisterOpaqueClass<Context>();

	struct EarliestOpaqueClassRegistrations
	{
		registration<class OpaqueClass> OpaqueClass =
			OpaqueFactoryManager::RegisterOpaqueClass<OpaqueClassImpl>();
		//registration<class OpaqueClass> OpaqueProcFunc =
		//	OpaqueFactoryManager::RegisterOpaqueClass<OpaqueProcFuncImpl>();
	};
}

Symbol Context::symbol()
{
	return detail::symbols::Context::symbol();
}

OpaqueClass Context::symbolic_type()
{
	static const OpaqueClass gSymbolicType =
		(OpaqueClass)ThisContext::Evaluate(Access { (Expression)Literal { RootObject() }, symbol() });

	return gSymbolicType;
}

shared_ptr<Context> Context::GetCurrent()
{
	static pid_t gPid = getpid();
	thread_local shared_ptr<Context> tContext;

	// TODO: Make this more thread safe.
	if (gPid != getpid())
	{
		gPid = getpid();
		tContext = nullptr;
	}

	if (!tContext)
		tContext = Channel::GetCurrent()->GetContext();

	return tContext;
}

Context::Context(shared_ptr<detail::OpaqueStub> stub) :
	Opaque(move(stub)),
	mAppInstance((shared_ptr<AppInstance>)ThisContext::Evaluate(Access { (Expression)Literal { (Object)this }, symbols::Context::AppInstance::symbol() })),
	mDomain((shared_ptr<Domain>)ThisContext::Evaluate(Access { (Expression)Literal { (Object)this }, symbols::Context::Domain::symbol() }))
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
			else if (container.mData.HasBuiltinField(field))
				return container.mData.GetBuiltinField(field);
			else
				throw logic_error("Field \"" + field.to_string() + "\" not defined for given object.");
		}

		Object operator ()(const Apply& expression) const
		{
			auto func = (Function)Evaluate(*expression.Function);
			auto argument = Evaluate(*expression.Argument);

			return func.Apply(argument);
		}

		Object operator ()(const Invoke& expression) const
		{
			auto procedure = (Procedure)Evaluate(*expression.Procedure);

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
	};

	return Visitor { }.Evaluate(expression);
}
