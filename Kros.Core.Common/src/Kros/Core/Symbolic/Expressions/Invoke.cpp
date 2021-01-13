#include "Invoke.hpp"

#include <memory>
#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

Invoke::Invoke(const Expression &procedure) :
	mProcedure(procedure.clone_shared())
{
}

Invoke::Invoke(Expression &&procedure) :
	mProcedure(move(procedure).clone_shared())
{
}

Invoke::Invoke(poly_any<Expression> &&procedure) :
	mProcedure(move(procedure)->clone_shared())
{
}

bool Invoke::equals(const Expression &other) const
{
	if (ExpressionType::Invoke == other.GetType())
	{
		const Invoke &otherInvoke = static_cast<const Invoke &>(other);

		return mProcedure->equals(*otherInvoke.mProcedure);
	}
	else
		return false;
}

bool Invoke::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Invoke == otherType)
	{
		const Invoke &otherInvoke = static_cast<const Invoke &>(other);

		return mProcedure->less_than(*otherInvoke.mProcedure);
	}
	else
		return ExpressionType::Invoke < otherType;
}

size_t Invoke::hash_code() const
{
	return combined_hash(ExpressionType::Invoke, *mProcedure);
}

DEFINE_CLONE_OVERRIDES(Expression, Invoke);

utf8 Invoke::ToString() const
{
	return mProcedure->ToString() + "!";
}

Expression::ExpressionType Invoke::GetType() const
{
	return ExpressionType::Invoke;
}

poly_any<Expression> Invoke::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return Invoke(mProcedure->Substituted(oldExpression, newExpression));
}

bool Invoke::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	if (ExpressionType::Invoke == expression.GetType())
	{
		const Invoke &otherInvoke = static_cast<const Invoke &>(expression);

		return mProcedure->PatternMatches(*otherInvoke.mProcedure, placeholderValues);
	}
	else
		return false;
}
