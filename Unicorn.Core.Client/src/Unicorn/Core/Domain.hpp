#ifndef Unicorn_Core_Domain_hpp
#define Unicorn_Core_Domain_hpp

#include <memory>
#include "RemoteObject.hpp"

namespace Unicorn
{
namespace Core
{
	class Domain :
		public virtual RemoteObject
	{
		public:
			// TODO: std::shared_ptr<System> GetSystem();
			// TODO: std::shared_ptr<Session> GetSession();
			// TODO: std::shared_ptr<Activity> GetParentActivity();
		private:
			Domain(RemoteReference reference);
	};
}
}

#endif
