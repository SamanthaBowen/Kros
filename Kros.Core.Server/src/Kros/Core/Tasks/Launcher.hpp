#ifndef Kros_Core_Tasks_Launcher_hpp
#define Kros_Core_Tasks_Launcher_hpp

#include "Task.hpp"

namespace Kros::Core
{
	class Activity;
	class Service;

	template <typename T>
	class Launcher
	{
		public:
			virtual ~Launcher() = default;

			std::shared_ptr<T> Launch(T::Intent intent) const;
		private:
			virtual T::Class GetClass(const T::Intent& intent) const = 0;
	};

	using ActivityLauncher = Launcher<Activity>;
	using ServiceLauncher = Launcher<Service>;
};

#include "Activity.hpp"
#include "Service.hpp"

#endif
