#include "Symbol.hpp"

#include "detail/Subsymbol.hpp"
#include "Unicorn/Core/Interface.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

Symbol::Symbol(Core::Interface *interface, uint32_t supersymbolIndex, const std::string &name, uint32_t index) :
	mInterface(interface),
	mSupersymbolIndex(supersymbolIndex),
	mName(name),
	mIndex(index)
{
}

Symbol::~Symbol()
{
}

shared_ptr<const Interface> Symbol::GetInterface() const
{
	return mInterface->shared_from_this();
}

shared_ptr<Interface> Symbol::GetInterface()
{
	return mInterface->shared_from_this();
}

shared_ptr<const Symbol> Symbol::GetSupersymbol() const
{
	return shared_ptr<const Symbol>(GetInterface(), mInterface->GetSymbol(mSupersymbolIndex));
}

string Symbol::GetName() const
{
	return mName;
}

string Symbol::GetFullName() const
{
	string name;

	if (mName.find('.') == string::npos)
		name = mName;
	else
		name = '\'' + mName + '\'';

	auto supersymbol = GetSupersymbol();

	if (supersymbol)
		return supersymbol->GetFullName() + '.' + mName;
	else
		return mName;
}

shared_ptr<const Symbol> Symbol::GetSubsymbol(const string &name) const
{
	if (mSubsymbolsIndexesByName.count(name))
		return shared_ptr<const Symbol>(GetInterface(), mInterface->GetSymbol(mSubsymbolsIndexesByName.at(name)));
	else
		return nullptr;
}

shared_ptr<Symbol> Symbol::GetSubsymbol(const string &name)
{
	if (mSubsymbolsIndexesByName.count(name))
		return shared_ptr<Symbol>(GetInterface(), mInterface->GetSymbol(mSubsymbolsIndexesByName.at(name)));
	else
		return nullptr;
}

shared_ptr<Symbol> Symbol::CreateSubsymbol(const string &name)
{
	auto subsymbol = GetInterface()->CreateSymbol(mIndex, name);

	mSubsymbolsIndexesByName.emplace(name, subsymbol->mIndex);

	return subsymbol;
}
