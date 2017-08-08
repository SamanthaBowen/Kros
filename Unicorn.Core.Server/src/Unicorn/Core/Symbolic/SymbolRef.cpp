#include "SymbolRef.hpp"

#include "Symbol.hpp"
#include "detail/Subsymbol.hpp"
#include "Unicorn/Core/Interface.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

SymbolRef::SymbolRef(const Symbol *symbol) :
	mInterface(symbol->GetInterface()),
	mHalfIndex(symbol->mIndex)
{
}

SymbolRef::SymbolRef(const shared_ptr<const Symbol> &symbol) :
	SymbolRef(symbol.get())
{
}

SymbolRef::SymbolRef(const shared_ptr<Symbol> &symbol) :
	SymbolRef(symbol.get())
{
}

SymbolRef::~SymbolRef()
{
}

SymbolRef::operator const Symbol *() const
{
	return mInterface->GetSymbol(mHalfIndex);
}

SymbolRef::operator shared_ptr<const Symbol>() const
{
	return shared_ptr<const Symbol>(mInterface, (const Symbol *)(this));
}
