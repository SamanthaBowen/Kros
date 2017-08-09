#ifndef Unicorn_Core_Context_hpp
#define Unicorn_Core_Context_hpp

#include <memory>
#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>

#include "Interface.hpp"
#include "Symbolic/SymbolRef.hpp"

namespace Unicorn
{
namespace Core
{
	class Context
	{
		public:
			Context();

			Symbolic::SymbolRef GetSymbol(uint64_t index);
			uint64_t GetSymbolIndex(const Symbolic::SymbolRef &symbol);
		private:
			boost::bimaps::bimap
			<
				boost::bimaps::unordered_set_of<std::shared_ptr<Interface>>,
				boost::bimaps::unordered_set_of<uint32_t>
			> mInterfaces;

			void LinkInterface(const std::shared_ptr<Interface> &interface, uint32_t halfIndex);
	};
}
}

#endif
