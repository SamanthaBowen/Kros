#include "Kros/Core/Symbolic/Interface.hpp"

#include "Kros/Core/detail/RuntimeProtocol.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Symbolic;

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
