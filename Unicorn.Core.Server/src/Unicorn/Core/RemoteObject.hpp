#ifndef Unicorn_Core_RemoteObject_hpp
#define Unicorn_Core_RemoteObject_hpp

#include <memory>
#include <vector>

#include "Unicorn/Core/RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;
	class Domain;

	class RemoteObject
	{
		friend class Core::Context;
		friend class Core::Domain;

		public:
			virtual ~RemoteObject();
		protected:
			RemoteObject();
		private:
			RemoteReference mRef;
			std::vector<std::shared_ptr<Domain>> mHosts;

			RemoteObject(RemoteReference ref);
	};
}
}

#endif
