#include "Literal.hpp"

#include <memory>
#include <Unicorn/Utils/Hash/hash.hpp>

#include "Unicorn/Core/RemoteReference.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic::Codecs;
using namespace Unicorn::Core::Symbolic::Expressions;

bool Literal::equals(const Expression &other) const
{
	if (ExpressionType::Literal == other.GetType())
	{
		const Literal &otherLiteral = static_cast<const Literal &>(other);

		return (mObject == otherLiteral.mObject);
	}
	else
		return false;
}

bool Literal::less_than(const Expression &other) const
{
	auto otherType = other.GetType();

	if (ExpressionType::Literal == otherType)
	{
		const Literal &otherLiteral = static_cast<const Literal &>(other);

		return (mObject < otherLiteral.mObject);
	}
	else
		return ExpressionType::Literal < otherType;
}

size_t Literal::hash_code() const
{
	return combined_hash(ExpressionType::Literal, mObject);
}

DEFINE_CLONE_OVERRIDES(Expression, Literal);

utf8 Literal::ToString() const
{
	return mObject.to_string();
}

Expression::ExpressionType Literal::GetType() const
{
	return ExpressionType::Literal;
}

poly_any<Expression> Literal::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return *this;
}

bool Literal::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(expression);
}
