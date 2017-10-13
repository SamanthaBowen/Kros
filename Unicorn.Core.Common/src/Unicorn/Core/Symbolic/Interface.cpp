#include "Interface.hpp"

#include "detail/SymbolData.hpp"

using namespace std;
using namespace boost::uuids;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

Interface::Interface(const Id &id, bool exporting) :
	mUuid(id.Uuid),
	mExporting(exporting)
{
	Initialize(utf8(id.ReverseDomainName));
}

Interface::Interface(Id &&id, bool exporting) :
	mUuid(move(id.Uuid)),
	mExporting(exporting)
{
	Initialize(move(id.ReverseDomainName));
}

Interface::Interface(uuid &&uuid, utf8 &&reverseDomainName, bool exporting) :
	mUuid(std::move(uuid)),
	mExporting(exporting)
{
	Initialize(move(reverseDomainName));
}

void Interface::Initialize(utf8 &&name)
{
	// Add SymbolData for this. Since Interfaces have their own symbol.
	mMasterList.emplace_back(MaxHalfIndex, move(name), 0);
}

Interface::~Interface()
{
}

Symbol Interface::GetSymbol(uint32_t symbolHalfIndex)
{
	if (symbolHalfIndex < mMasterList.size())
		return Symbol(shared_from_this(), symbolHalfIndex);
	else
		return nullptr;
}

const SymbolData *Interface::GetSymbolData(uint32_t symbolHalfIndex) const
{
	return &(mMasterList[symbolHalfIndex]);
}

SymbolData *Interface::GetSymbolData(uint32_t symbolHalfIndex)
{
	return &(mMasterList[symbolHalfIndex]);
}

// Interface::CreateSymbol implemented seperately on Client and Server.

void Interface::SetSymbol(uint32_t supersymbolIndex, Utils::Text::utf8 &&name, uint32_t symbolHalfIndex)
{
	auto listSize = mMasterList.size();

	if (listSize <= symbolHalfIndex)
		mMasterList.resize(symbolHalfIndex + 1);

	mMasterList.at(supersymbolIndex).SubsymbolsIndexesByName.emplace(name, symbolHalfIndex);
	mMasterList[symbolHalfIndex] = SymbolData(supersymbolIndex, move(name), symbolHalfIndex);
}

Id Interface::GetId() const
{
	return Id(mUuid, GetName());
}

utf8 Interface::GetName() const
{
	return GetSymbolData(0)->Name;
}

Symbol Interface::GetInterfaceSymbol()
{
	return Symbol(shared_from_this(), 0);
}
