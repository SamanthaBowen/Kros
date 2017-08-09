#include "Interface.hpp"

#include "Symbolic/detail/SymbolData.hpp"

using namespace std;
using namespace boost::uuids;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

Interface::Interface(const Id &id) :
	mUuid(id.Uuid),
	mMasterList(make_unique<vector<SymbolData>>())
{
	Initialize(utf8(id.ReverseDomainName));
}

Interface::Interface(Id &&id) :
	mUuid(move(id.Uuid)),
	mMasterList(make_unique<vector<SymbolData>>())
{
	Initialize(move(id.ReverseDomainName));
}

Interface::Interface(uuid &&uuid, utf8 &&reverseDomainName) :
	mUuid(std::move(uuid)),
	mMasterList(make_unique<vector<SymbolData>>())
{
	Initialize(move(reverseDomainName));
}

void Interface::Initialize(utf8 &&name)
{
	// Add SymbolData for this. Since Interfaces have their own symbol.
	mMasterList->emplace_back(MaxHalfIndex, move(name), 0);
}

Interface::~Interface()
{
}

SymbolRef Interface::GetSymbol(uint32_t symbolHalfIndex)
{
	if (symbolHalfIndex < mMasterList->size())
		return SymbolRef(shared_from_this(), symbolHalfIndex);
	else
		return nullptr;
}

const SymbolData *Interface::GetSymbolData(uint32_t symbolHalfIndex) const
{
	return &(*mMasterList)[symbolHalfIndex];
}

SymbolData *Interface::GetSymbolData(uint32_t symbolHalfIndex)
{
	return &(*mMasterList)[symbolHalfIndex];
}

uint32_t Interface::CreateSymbol(uint32_t superSymbolIndex, Utils::Text::utf8 &&name)
{
	auto halfIndex = (*mMasterList).size();

	if (MaxHalfIndex < halfIndex)
		throw out_of_range("Interfaces can only have a maximum of uint32.MaxValue - 1 Symbols, including itself.");

	mMasterList->at(superSymbolIndex).SubsymbolsIndexesByName.emplace(name, halfIndex);
	mMasterList->emplace_back(superSymbolIndex, move(name), halfIndex);
	return halfIndex;
}

Id Interface::GetId() const
{
	return Id(mUuid, GetName());
}

utf8 Interface::GetName() const
{
	return GetSymbolData(0)->Name;
}

SymbolRef Interface::GetInterfaceSymbol()
{
	return SymbolRef(shared_from_this(), 0);
}
