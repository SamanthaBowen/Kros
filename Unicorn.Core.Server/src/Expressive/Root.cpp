#include <memory>
#include "Root.hpp"

using namespace Unicorn::Core::Expressive;

bool Root::equals(const Expression &other) const
{
	return ExpressionType::Root == other.GetType();
}

DEFINE_CLONE_OVERRIDES(Expression, Root);

std::string Root::ToString() const
{
	return "~";
}

Expression::ExpressionType Root::GetType() const
{
	return ExpressionType::Root;
}
