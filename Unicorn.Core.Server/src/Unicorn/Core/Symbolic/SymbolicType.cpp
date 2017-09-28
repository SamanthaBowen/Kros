#include "SymbolicType.hpp"

#include "Common/Standard.hpp"
#include "Expressions/Expressions.hpp"

using namespace std;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

static unique_ptr<Expression> Express(std::type_index typeIndex)
{
	// TODO: map

	if (typeIndex == typeid(void))
		return Common::Standard::Unit::expression().clone_unique();
	else if (typeIndex == typeid(bool))
		return Common::Standard::Bool::expression().clone_unique();
	else
		throw logic_error("Internal Unicorn Error: Our Bad!");
}

SymbolicType::SymbolicType(std::type_index typeIndex) :
	mUniqueExpression(Express(typeIndex))
{
}
