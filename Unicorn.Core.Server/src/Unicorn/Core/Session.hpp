#ifndef Unicorn_Core_Session_hpp
#define Unicorn_Core_Session_hpp

#include <memory>

#include "Activity.hpp"

namespace Unicorn
{
namespace Core
{
	class System;

	class Session :
		public Activity
	{
		friend class Core::System;

		public:
			// TODO: static std::shared_ptr<Session> GetCurrent();
		private:
			// TODO: std::unordered_set<std::shared_ptr<Application>> mForkedApplications;

			Session(std::unordered_set<std::shared_ptr<Runtime>> &&runtimes);
	};
}
}

#endif
