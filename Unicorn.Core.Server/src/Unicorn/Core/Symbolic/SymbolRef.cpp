#include "SymbolRef.hpp"

#include "detail/SymbolData.hpp"
#include "Unicorn/Core/Interface.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

SymbolRef::SymbolRef(const std::shared_ptr<Core::Interface> &interface, uint32_t halfIndex) :
	mInterface(interface),
	mHalfIndex(halfIndex)
{
}

shared_ptr<Interface> SymbolRef::GetInterface() const
{
	return mInterface;
}

SymbolRef SymbolRef::GetSupersymbol() const
{
	return SymbolRef(mInterface, mInterface->GetSymbolData(mHalfIndex)->SupersymbolIndex);
}

utf8 SymbolRef::GetName() const
{
	return mInterface->GetSymbolData(mHalfIndex)->Name;
}

utf8 SymbolRef::GetFullName() const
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

SymbolRef SymbolRef::GetSubsymbol(const utf8 &name) const
{
	return SymbolRef(mInterface, mInterface->GetSymbolData(mHalfIndex)->SubsymbolsIndexesByName.at(name));
}

SymbolRef SymbolRef::CreateSubsymbol(const utf8 &name) const
{
	return SymbolRef(mInterface, mInterface->CreateSymbol(mHalfIndex, utf8(name)));
}
