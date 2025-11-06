#include "Context.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Symbolic/Procedure.hpp>
#include <Kros/Core/Symbolic/Struct.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::Expressions;

Symbol Context::symbol()
{
	return detail::symbols::Context::symbol();
}

OpaqueClass Context::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Context>();

	return gSymbolicType;
}

namespace
{
	thread_local shared_ptr<Context> tContext;
}

shared_ptr<Context> Context::GetCurrent()
{
	const auto continuation = tContext->GetContinuation();

	if (tContext.get() != continuation)
		tContext = static_pointer_cast<Context>(continuation->shared_from_this());

	return tContext;
}

void Context::SetCurrent(shared_ptr<Context> context)
{
	tContext = move(context);
}

Context::Context() :
	Context(symbolic_type())
{
}

Context::Context(OpaqueClass class_) :
	Opaque(move(class_)),
	mParent(Context::GetCurrent())
{
}

shared_ptr<Context> Context::GetParent()
{
	return mParent;
}

Object ThisContext::Evaluate(const Expression& expression)
{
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
				Domain::GetCurrent()->TryGetInterfaceDefinition(field.GetInterface());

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
			auto func = Evaluate(*expression.Function);
			auto argument = Evaluate(*expression.Argument);

			return object_cast<Function>(func).Apply(move(argument));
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
