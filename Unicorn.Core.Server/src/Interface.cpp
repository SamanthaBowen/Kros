#include "Interface.hpp"

using namespace std;
using namespace boost::uuids;

using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Expressive;

Interface::Interface(const Id &id) :
	Symbol(nullptr, id.GetReverseDomainName()),
	mUuid(id.GetUuid())
{
}

Interface::Interface(Id &&id) :
	Symbol(nullptr, std::move(id.GetReverseDomainName())),
	mUuid(std::move(id.GetUuid()))
{
}

Interface::Interface(uuid &&uuid, string &&reverseDomainName) :
	Symbol(nullptr, std::move(reverseDomainName)),
	mUuid(std::move(uuid))
{
}

Id Interface::GetId() const
{
	return Id(mUuid, GetName());
}
