#include "Root.hpp"

#include <memory>
#include <Kros/Utils/Hash/hash.hpp>

using namespace std;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Core::Symbolic::Expressions;

bool Root::equals(const Expression &other) const
{
	return ExpressionType::Root == other.GetType();
}

bool Root::less_than(const Expression &other) const
{
	return ExpressionType::Root < other.GetType();
}

size_t Root::hash_code() const
{
	return combined_hash(ExpressionType::Root);
}

DEFINE_CLONE_OVERRIDES(Expression, Root);

utf8 Root::ToString() const
{
	return "~";
}

Expression::ExpressionType Root::GetType() const
{
	return ExpressionType::Root;
}

poly_any<Expression> Root::Substituted(const Expression &oldExpression, const Expression &newExpression) const
{
	if (equals(oldExpression))
		return newExpression;
	else
		return *this;
}

bool Root::PatternMatches
(
	const Expression &expression,
	unordered_map<Symbol, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(expression);
}
