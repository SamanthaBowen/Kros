#include "Return.hpp"

#include <memory>
#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

Return::Return(const Expression &value) :
	mValue(value.clone_shared())
{
}

Return::Return(Expression &&value) :
	mValue(move(value).clone_shared())
{
}

Return::Return(Utils::poly_any<Expression> &&value) :
	mValue(move(value)->clone_shared())
{
}

bool Return::equals(const Expression &other) const
{
	if (ExpressionType::Return == other.GetType())
	{
		const Return &otherReturn = static_cast<const Return &>(other);

		return mValue->equals(*otherReturn.mValue);
	}
	else
		return false;
}

bool Return::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Return == otherType)
	{
		const Return &otherReturn = static_cast<const Return &>(other);

		return mValue->less_than(*otherReturn.mValue);
	}
	else
		return ExpressionType::Return < otherType;
}

size_t Return::hash_code() const
{
	return combined_hash(ExpressionType::Return, *mValue);
}

DEFINE_CLONE_OVERRIDES(Expression, Return);

utf8 Return::ToString() const
{
	return u8"¡return(" + mValue->ToString() + ")";
}

Expression::ExpressionType Return::GetType() const
{
	return ExpressionType::Return;
}

poly_any<Expression> Return::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return Return(mValue->Substituted(oldExpression, newExpression));
}

bool Return::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	if (ExpressionType::Return == expression.GetType())
	{
		const Return &otherReturn = static_cast<const Return &>(expression);

		return mValue->PatternMatches(*otherReturn.mValue, placeholderValues);
	}
	else
		return false;
}
