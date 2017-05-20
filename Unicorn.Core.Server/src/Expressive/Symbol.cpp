#include "Symbol.hpp"

using namespace std;
using namespace Unicorn::Core::Expressive;

shared_ptr<Symbol> Symbol::GetSupersymbol() const
{
	return mSupersymbol;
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

	if (mSupersymbol)
		return mSupersymbol->GetFullName() + '.' + mName;
	else
		return mName;
}

shared_ptr<Symbol> Symbol::CreateSubsymbol(const string &name)
{
	// TODO: Use make_shared.
	return shared_ptr<Symbol>(new Symbol(shared_from_this(), name));
}

shared_ptr<Symbol> Symbol::CreateSubsymbol(string &&name)
{
	// TODO: Use make_shared.
	return shared_ptr<Symbol>(new Symbol(shared_from_this(), move(name)));
}

Symbol::Symbol(shared_ptr<Symbol> supersymbol, const string &name) :
	mSupersymbol(supersymbol),
	mName(name)
{
}
