/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
			// TODO: cupl::registry_set<ActivityClass> mActivityClasses;
			// TODO: std::unique_ptr<ActivityLauncher> mActivityLauncherGeneral;
	};
};

#endif
