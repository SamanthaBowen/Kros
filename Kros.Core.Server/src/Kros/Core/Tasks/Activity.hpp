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

#ifndef Kros_Core_Tasks_Activity_hpp
#define Kros_Core_Tasks_Activity_hpp

#include "Task.hpp"
#include "ActivityIntent.hpp"

namespace Kros::Core
{
	class Session;

	class Activity :
		public Task
	{
		public:
			using direct_bases = std::tuple<Task>;

			using Class = ActivityClass;
			using Intent = ActivityIntent;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			Activity(ActivityIntent intent);

			// TODO: ActivityClass GetClass() const;
			std::shared_ptr<Session> GetSession() const;
			ActivityIntent GetIntent() const;
		private:
			std::shared_ptr<Session> mSession;
			ActivityIntent mIntent;

			virtual Core::Intent GetIntentImpl() const override;
	};
};

#include "Kros/Core/Session.hpp"

#endif
