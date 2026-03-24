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

#ifndef Kros_Core_Tasks_Service_hpp
#define Kros_Core_Tasks_Service_hpp

#include "Task.hpp"
#include "ServiceIntent.hpp"

namespace Kros::Core
{
	class Service :
		public Task
	{
		public:
			using direct_bases = std::tuple<Task>;

			using Class = ServiceClass;
			using Intent = ServiceIntent;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			Service(ServiceIntent intent);

			// TODO: ServiceClass GetClass() const;
			ServiceIntent GetIntent() const;
		private:
			ServiceIntent mIntent;

			virtual Core::Intent GetIntentImpl() const override;
	};
};

#endif
