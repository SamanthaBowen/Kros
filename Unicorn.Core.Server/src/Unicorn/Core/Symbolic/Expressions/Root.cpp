#include <memory>
#include <Unicorn/Utils/combined_hash.hpp>

#include "Root.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic::Expressions;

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

bool Root::PatternMatches
(
	const Expression &expression,
	unordered_map<SymbolRef, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(expression);
}
