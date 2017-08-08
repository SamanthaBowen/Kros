#ifndef Unicorn_Core_Interface_hpp
#define Unicorn_Core_Interface_hpp

#include <limits>
#include <memory>
#include <vector>

#include <boost/uuid/uuid.hpp>
#include <Unicorn/Utils/Id.hpp>

#include "Symbolic/Symbol.hpp"

namespace Unicorn
{
namespace Core
{
	namespace Symbolic
	{
	namespace detail
	{
		class Subsymbol;
	}
	}

	class Interface final :
		public Symbolic::Symbol, public std::enable_shared_from_this<Interface>
	{
		friend class Symbolic::SymbolRef;
		friend class Symbolic::Symbol;
		friend class Symbolic::detail::Subsymbol;

		public:
			Interface(const Utils::Id &id);
			Interface(Utils::Id &&id);
			Interface(boost::uuids::uuid &&uuid, std::string &&reverseDomainName);
			~Interface();
			Utils::Id GetId() const;
		private:
			boost::uuids::uuid mUuid;
			std::unique_ptr<std::vector<Symbolic::detail::Subsymbol>> mMasterList;

			const Symbolic::Symbol *GetSymbol(uint32_t index) const;
			Symbolic::Symbol *GetSymbol(uint32_t index);
			std::shared_ptr<Symbolic::Symbol> CreateSymbol(uint32_t superSymbolIndex, const std::string &name);
	};
}
}

#endif
