#ifndef Unicorn_Core_Symbolic_detail_SymbolData_hpp
#define Unicorn_Core_Symbolic_detail_SymbolData_hpp

#include <unordered_map>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace detail
{
	struct SymbolData
	{
		uint32_t SupersymbolIndex;
		Utils::Text::utf8 Name;
		uint32_t Index;
		std::unordered_map<Utils::Text::utf8, uint32_t> SubsymbolsIndexesByName;

		inline SymbolData(uint32_t supersymbolIndex, Utils::Text::utf8 &&name, uint32_t index) :
			SupersymbolIndex(supersymbolIndex),
			Name(std::move(name)),
			Index(index)
		{
		}
	};
}
}
}
}

#endif
