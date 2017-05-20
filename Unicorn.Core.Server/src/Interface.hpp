#ifndef Unicorn_Core_Interface_hpp
#define Unicorn_Core_Interface_hpp

#include <boost/uuid/uuid.hpp>
#include "Utils/Id.hpp"

#include "Expressive/Symbol.hpp"

namespace Unicorn
{
namespace Core
{
	class Interface :
		public Expressive::Symbol
	{
		public:
			Interface(const Utils::Id &id);
			Interface(Utils::Id &&id);
			Interface(boost::uuids::uuid &&uuid, std::string &&reverseDomainName);
			virtual ~Interface() = default;

			Utils::Id GetId() const;
		private:
			boost::uuids::uuid mUuid;
	};
}
}

#endif
