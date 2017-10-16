#include "Symbol.hpp"

#include "detail/SymbolData.hpp"
#include "Interface.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

Symbol::Symbol(const shared_ptr<Interface> &interface, uint32_t halfIndex) :
	mInterface(interface),
	mHalfIndex(halfIndex)
{
}

shared_ptr<Interface> Symbol::GetInterface() const
{
	return mInterface;
}

Symbol Symbol::GetSupersymbol() const
{
	return Symbol(mInterface, mInterface->GetSymbolData(mHalfIndex)->SupersymbolIndex);
}

utf8 Symbol::GetName() const
{
	return mInterface->GetSymbolData(mHalfIndex)->Name;
}

utf8 Symbol::GetFullName() const
{
	utf8 name = GetName();

	// HACK: There should be a find_character function.
	if (static_cast<const string &>(name).find('.') != string::npos)
		name = "\'" + name + "\'";

	auto supersymbol = GetSupersymbol();

	if (supersymbol)
		return supersymbol.GetFullName() + "." + name;
	else
		return name;
}

Symbol Symbol::GetSubsymbol(const utf8 &name) const
{
	auto symbolData = mInterface->GetSymbolData(mHalfIndex);
	auto &subsymbolsIndexesByName = symbolData->SubsymbolsIndexesByName;

	if (subsymbolsIndexesByName.count(name) > 0)
		return Symbol(mInterface, symbolData->SubsymbolsIndexesByName.at(name));
	else
	{
		if (mInterface->mExporting)
		{
			// TODO: Throw SymbolNotFound exception.
		}
		else
			return Symbol(mInterface, mInterface->CreateSymbol(mHalfIndex, utf8(name)));
	}
}

Symbol Symbol::GetOrCreateSubsymbol(const utf8 &name) const
{
	// TODO: Different behavior for import and export.

	if (mInterface->GetSymbolData(mHalfIndex)->SubsymbolsIndexesByName.count(name) > 0)
		return Symbol(mInterface, mInterface->GetSymbolData(mHalfIndex)->SubsymbolsIndexesByName.at(name));
	else
		return Symbol(mInterface, mInterface->CreateSymbol(mHalfIndex, utf8(name)));
}
