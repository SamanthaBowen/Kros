// This pre-guard include avoids compile errors.
#include "Activity.hpp"

#ifndef Unicorn_Core_Session_hpp
#define Unicorn_Core_Session_hpp

#include <memory>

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
			virtual ~Session() = default;

			// TODO: static std::shared_ptr<Session> GetCurrent();
		private:
			// TODO: std::unordered_set<std::shared_ptr<Application>> mForkedApplications;

			Session(std::unordered_set<std::shared_ptr<Runtime>> &&runtimes);
	};
}
}

#endif
