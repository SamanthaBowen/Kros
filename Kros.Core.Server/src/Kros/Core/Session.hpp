#ifndef Kros_Core_Session_hpp
#define Kros_Core_Session_hpp

#include "Tasks/Activity.hpp"
#include "Tasks/Service.hpp"
#include "Tasks/Intents.hpp"

namespace Kros::Core
{
	class Session :
		public Service
	{
		public:
			using direct_bases = std::tuple<Service>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			Session(Intents::ActivateSessionIntent intent);

			// TODO: std::shared_ptr<Agent> GetAgent() const;
		protected:
			std::shared_ptr<Activity> Launch(ActivityIntent intent);
		private:
			// TODO: Utils::registry_set<ActivityClass> mActivityClasses;
			// TODO: std::unique_ptr<ActivityLauncher> mActivityLauncherGeneral;
	};
};

#endif
