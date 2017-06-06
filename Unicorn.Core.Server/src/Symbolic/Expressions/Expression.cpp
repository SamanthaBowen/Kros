#include "Expression.hpp"

using namespace Unicorn::Core::Symbolic::Expressions;

Expression::~Expression()
{
}

Access Expression::Acs(std::shared_ptr<Symbol> symbol) const
{
	return Expressions::Access(*this, symbol);
}

Apply Expression::Aply(Expression &&argument) const
{
	return Expressions::Apply(*this, argument);
}
