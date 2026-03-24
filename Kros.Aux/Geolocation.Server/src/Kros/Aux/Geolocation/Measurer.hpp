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

#ifndef Kros_Aux_Geolocation_Measurer_hpp
#define Kros_Aux_Geolocation_Measurer_hpp

#include <boost/signals2/signal.hpp>

#include "Status.hpp"

namespace Kros::Aux::Geolocation
{
	//! \brief Represents a sensor or measurement device that provides position and orientation information in Earth's reference frame.
	class Measurer
	{
		public:
			// TODO: This should be Space instead of Status?
			//! \brief Gets the measured position and orientation.
			Status GetStatus() const;

			//! \param handler A function object with signiture `void (const Status& oldValue, const Status& newValue)`.
			template <typename Handler>
			boost::signals2::connection AddStatusChangedHandler(Handler &&handler);
		protected:
			void SetStatus(const Status &newStatus);
		private:
			boost::signals2::signal<void (const Status &oldValue, const Status &newValue)> mStatusChanged;

			Status mStatus;
	};

	template <typename Handler>
	inline boost::signals2::connection Measurer::AddStatusChangedHandler(Handler &&handler)
	{
		return mStatusChanged.connect(std::forward<Handler>(handler));
	}
}

#endif
