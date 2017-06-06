#include "Interface.hpp"

using namespace std;
using namespace boost::uuids;

using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

Interface::Interface(const Id &id) :
	Symbol(nullptr, nullptr, id.GetReverseDomainName()),
	mUuid(id.GetUuid())
{
}

Interface::Interface(Id &&id) :
	Symbol(nullptr, nullptr, std::move(id.GetReverseDomainName())),
	mUuid(std::move(id.GetUuid()))
{
}

Interface::Interface(uuid &&uuid, string &&reverseDomainName) :
	Symbol(nullptr, nullptr, std::move(reverseDomainName)),
	mUuid(std::move(uuid))
{
}

shared_ptr<Interface> Interface::GetInterface()
{
	return shared_from_this();
}

Id Interface::GetId() const
{
	return Id(mUuid, GetName());
}
