#include "Interface.hpp"

using namespace boost::uuids;
using namespace Unicorn::Utils;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Expressive;

Interface::Interface(const Id &id) :
	Symbol(nullptr, id.GetReverseDomainName()),
	mUuid(id.GetUuid())
{
}

Id Interface::GetId() const
{
	return Id(mUuid, GetName());
}
