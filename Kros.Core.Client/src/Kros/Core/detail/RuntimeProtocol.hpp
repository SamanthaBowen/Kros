#ifndef Kros_Core_detail_RuntimeProtocol_hpp
#define Kros_Core_detail_RuntimeProtocol_hpp

#include <Kros/Utils/Id.hpp>
#include <Kros/Utils/Text/utf.hpp>

namespace Kros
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
