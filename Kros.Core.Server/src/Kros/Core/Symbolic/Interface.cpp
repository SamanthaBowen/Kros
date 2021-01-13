#include "Unicorn/Core/Symbolic/Interface.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

uint32_t Interface::CreateSymbol(uint32_t supersymbolIndex, Utils::Text::utf8 &&name)
{
	int32_t halfIndex;

	if (mExporting)
		halfIndex = mMasterList.size();
	else
		throw std::logic_error("Internal Unicorn Error: All Interfaces should be exported within the Core Server.");

	if (MaxHalfIndex < halfIndex)
		throw out_of_range("Interfaces can only have a maximum of uint32.MaxValue - 1 Symbols, including itself.");

	SetSymbol(supersymbolIndex, move(name), halfIndex);
	return halfIndex;
}
