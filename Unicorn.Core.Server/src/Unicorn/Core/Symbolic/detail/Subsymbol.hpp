#ifndef Unicorn_Core_Symbolic_detail_Subsymbol_hpp
#define Unicorn_Core_Symbolic_detail_Subsymbol_hpp

#include "Unicorn/Core/Symbolic/Symbol.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace detail
{
	class Subsymbol final :
		public Symbol
	{
		public:
			Subsymbol(Core::Interface *interface, uint32_t supersymbolIndex, const std::string &name, uint32_t index);
			~Subsymbol() = default;
	};
}
}
}
}

#endif
