#include "Expression.hpp"

using namespace Unicorn::Core::Expressive;

Expression::~Expression()
{
}

Access Expression::Acs(std::shared_ptr<Symbol> symbol) const
{
	return Expressive::Access(*this, symbol);
}

Apply Expression::Aply(Expression &&argument) const
{
	return Expressive::Apply(*this, argument);
}
