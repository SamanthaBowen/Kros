#include "../Symbolic/Symbol.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

// TODO: Separate Subsymbol type.

shared_ptr<Interface> Symbol::GetInterface()
{
	return mInterface;
}

shared_ptr<Symbol> Symbol::GetSupersymbol() const
{
	return mSupersymbol.lock();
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

	shared_ptr<Symbol> supersymbol = mSupersymbol.lock();

	if (supersymbol)
		return supersymbol->GetFullName() + '.' + mName;
	else
		return mName;
}

shared_ptr<Symbol> Symbol::GetSubsymbol(const string &name)
{
	if (mSubsymbolsByName.count(name))
		return shared_ptr<Symbol>(GetInterface(), mSubsymbolsByName.at(name).get());
	else
		return nullptr;
}

shared_ptr<Symbol> Symbol::CreateSubsymbol(const string &name)
{
	mSubsymbolsByName[name] = unique_ptr<Symbol>(new Symbol(GetInterface(), this, name));
	return GetSubsymbol(name);
}

Symbol::Symbol(shared_ptr<Interface> interface, Symbol *supersymbol, const string &name) :
	mInterface(interface),
	mSupersymbol(interface ? shared_ptr<Symbol>(interface, supersymbol) : nullptr),
	mName(name)
{
}
