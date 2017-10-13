#include "Unicorn/Core/Symbolic/Interface.hpp"

#include "Unicorn/Core/detail/RuntimeProtocol.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;

uint32_t Interface::CreateSymbol(uint32_t supersymbolIndex, Utils::Text::utf8 &&name)
{
	int32_t halfIndex;

	if (mExporting)
		halfIndex = RuntimeProtocol::ExportSymbol(CurrentContext::GetSymbolIndex(GetSymbol(supersymbolIndex)), name);
	else
		halfIndex = RuntimeProtocol::ImportSymbol(CurrentContext::GetSymbolIndex(GetSymbol(supersymbolIndex)), name);

	if (MaxHalfIndex < halfIndex)
		throw out_of_range("Interfaces can only have a maximum of uint32.MaxValue - 1 Symbols, including itself.");

	SetSymbol(supersymbolIndex, move(name), halfIndex);
	return halfIndex;
}
