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
