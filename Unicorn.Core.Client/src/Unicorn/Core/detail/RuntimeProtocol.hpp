#ifndef Unicorn_Core_detail_RuntimeProtocol_hpp
#define Unicorn_Core_detail_RuntimeProtocol_hpp

#include <Unicorn/Utils/Id.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
namespace detail
{
	namespace RuntimeProtocol
	{
		uint32_t ImportInterface(const Utils::Id &id);
		uint32_t ExportInterface(const Utils::Id &id);
		uint32_t ImportSymbol(uint64_t supersymbolIndex, const Utils::Text::utf8 &name);
		uint32_t ExportSymbol(uint64_t supersymbolIndex, const Utils::Text::utf8 &name);
	}
}
}
}

#endif
