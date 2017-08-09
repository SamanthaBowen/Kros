#include "Context.hpp"

#include "Symbolic/Common/Standard.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

Context::Context()
{
	LinkInterface(Common::Standard::interface, 0);
}

SymbolRef Context::GetSymbol(uint64_t index)
{
	uint32_t interfaceIndex = (index >> 32);

	const auto &interface = mInterfaces.right.at(interfaceIndex);
	return interface->GetSymbol(index & 0xffffffff);
}

uint64_t Context::GetSymbolIndex(const SymbolRef &symbol)
{
	return
		(uint64_t(mInterfaces.left.at(symbol.GetInterface())) << 32) |
		symbol.mHalfIndex;
}

void Context::LinkInterface(const std::shared_ptr<Interface> &interface, uint32_t halfIndex)
{
	mInterfaces.left.insert({interface, halfIndex});
}
