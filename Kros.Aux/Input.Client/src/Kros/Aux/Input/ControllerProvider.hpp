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

#ifndef Kros_Aux_Input_ControllerProvider_hpp
#define Kros_Aux_Input_ControllerProvider_hpp

#include <set>
#include <vector>
#include <boost/signals2/signal.hpp>

#include "Controller.hpp"

namespace Kros::Aux::Input
{
	class ControllerProvider
	{
		public:
			std::vector<std::shared_ptr<Controller>> GetControllers() const;

			template <typename Handler>
			boost::signals2::connection AddControllerAddedHandler(Handler&& handler) const;

			template <typename Handler>
			boost::signals2::connection AddControllerRemovedHandler(Handler&& handler) const;
		protected:
			void AddController(std::shared_ptr<Controller> controller);
			void RemoveController(const std::shared_ptr<Controller>& controller);
		private:
			std::set<std::shared_ptr<Controller>> mControllers;

			mutable boost::signals2::signal<void (const std::shared_ptr<Controller>&)> mControllerAdded;
			mutable boost::signals2::signal<void (const std::shared_ptr<Controller>&)> mControllerRemoved;
	};

	template <typename Handler>
	inline boost::signals2::connection ControllerProvider::AddControllerAddedHandler(Handler&& handler) const
	{
		return mControllerAdded.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection ControllerProvider::AddControllerRemovedHandler(Handler&& handler) const
	{
		return mControllerAdded.connect(std::forward<Handler>(handler));
	}
}

#endif
