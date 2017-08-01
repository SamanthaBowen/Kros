#include <memory>
#include <Unicorn/Utils/combined_hash.hpp>

#include "Root.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic::Expressions;

bool Root::equals(const Expression &other) const
{
	return ExpressionType::Root == other.GetType();
}

size_t Root::hash_code() const
{
	return combined_hash(ExpressionType::Root);
}

DEFINE_CLONE_OVERRIDES(Expression, Root);

string Root::ToString() const
{
	return "~";
}

Expression::ExpressionType Root::GetType() const
{
	return ExpressionType::Root;
}

bool Root::PatternMatches
(
	const shared_ptr<const Expression> &expression,
	unordered_map<shared_ptr<Symbol>, shared_ptr<const Expression>> &placeholderValues
) const
{
	return equals(*expression);
}

size_t Root::GetWriteSize() const
{
	return 1;
}
