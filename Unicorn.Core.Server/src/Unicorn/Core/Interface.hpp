#ifndef Unicorn_Core_Interface_hpp
#define Unicorn_Core_Interface_hpp

#include <boost/uuid/uuid.hpp>
#include <Unicorn/Utils/Id.hpp>

#include "Symbolic/Symbol.hpp"

namespace Unicorn
{
namespace Core
{
	class Interface :
		public Symbolic::Symbol, public std::enable_shared_from_this<Interface>
	{
		public:
			Interface(const Utils::Id &id);
			Interface(Utils::Id &&id);
			Interface(boost::uuids::uuid &&uuid, std::string &&reverseDomainName);
			virtual ~Interface() = default;

			virtual std::shared_ptr<Interface> GetInterface() override;
			Utils::Id GetId() const;
		private:
			boost::uuids::uuid mUuid;
	};
}
}

#endif
