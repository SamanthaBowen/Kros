#include "Interface.hpp"

#include "Symbolic/detail/Subsymbol.hpp"

using namespace std;
using namespace boost::uuids;

using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

static constexpr uint32_t cMaxHalfIndex = std::numeric_limits<uint32_t>::max();

Interface::Interface(const Id &id) :
	Symbol(this, cMaxHalfIndex, id.ReverseDomainName, 0),
	mUuid(id.Uuid),
	mMasterList(make_unique<vector<Subsymbol>>())
{
}

Interface::Interface(Id &&id) :
	Symbol(this, cMaxHalfIndex, std::move(id.ReverseDomainName), 0),
	mUuid(std::move(id.Uuid)),
	mMasterList(make_unique<vector<Subsymbol>>())
{
}

Interface::Interface(uuid &&uuid, string &&reverseDomainName) :
	Symbol(this, cMaxHalfIndex, std::move(reverseDomainName), 0),
	mUuid(std::move(uuid)),
	mMasterList(make_unique<vector<Subsymbol>>())
{
}

Interface::~Interface()
{
}

const Symbol *Interface::GetSymbol(uint32_t index) const
{
	if (index == 0)
		return this;
	else if (index == cMaxHalfIndex)
		return nullptr;
	else
		return &(*mMasterList)[index - 1];
}

Symbol *Interface::GetSymbol(uint32_t index)
{
	if (index == 0)
		return this;
	else if (index == cMaxHalfIndex)
		return nullptr;
	else
		return &(*mMasterList)[index - 1];
}

shared_ptr<Symbol> Interface::CreateSymbol(uint32_t superSymbolIndex, const string &name)
{
	auto index = (*mMasterList).size() + 1;

	if (index > cMaxHalfIndex)
		throw out_of_range("Interfaces can only have a maximum of uint32.MaxValue - 1, including itself.");

	mMasterList->emplace_back(this, superSymbolIndex, name, index);
	return shared_ptr<Symbol>(shared_from_this(), GetSymbol(index));
}

Id Interface::GetId() const
{
	return Id(mUuid, GetName());
}
