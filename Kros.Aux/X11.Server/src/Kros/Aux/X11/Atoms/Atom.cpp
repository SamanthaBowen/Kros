#include "Atom.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;

Atom::Atom(uint32_t id, latin1 name, AtomPurpose purpose) :
	IdentifiedObject(id),
	mName(move(name)),
	mPurpose(purpose)
{
}
