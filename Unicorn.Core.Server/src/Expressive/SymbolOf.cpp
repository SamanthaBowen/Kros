#include <string>
#include "SymbolOf.hpp"

using namespace std;
using namespace Unicorn::Core::Expressive;

SymbolOf::SymbolOf(shared_ptr<Symbol> symbol) :
	mSymbol(symbol)
{
}

bool SymbolOf::equals(const Expression &other) const
{
	if (ExpressionType::SymbolOf == other.GetType())
	{
		const SymbolOf &otherSymbolOf = static_cast<const SymbolOf &>(other);

		return mSymbol == otherSymbolOf.mSymbol;
	}
}

DEFINE_CLONE_OVERRIDES(Expression, SymbolOf);

string SymbolOf::ToString() const
{
	if (mSymbol)
		return "symbolof(" + mSymbol->GetFullName() + ')';
	else
		return "symbolof( )";
}

Expression::ExpressionType SymbolOf::GetType() const
{
	return ExpressionType::SymbolOf;
}
