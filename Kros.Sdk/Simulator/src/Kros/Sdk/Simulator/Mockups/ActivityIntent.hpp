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

#ifndef Kros_Sdk_Simulator_Mockups_ActivityIntent_hpp
#define Kros_Sdk_Simulator_Mockups_ActivityIntent_hpp

#include "ActivityResource.hpp"

namespace Kros::Sdk::Simulator::Mockups
{
	//! \brief Represents an Activity's intent, specifically including the resource to target.
	class ActivityIntent
	{
		public:
			ActivityIntent(ActivityResource resource);

			//! \brief Get the resource path as a list of path segments.
			const ActivityResource &GetResource() const;
			
			void SetResource(ActivityResource resource);
		private:
			ActivityResource mResource;
	};

	inline ActivityIntent::ActivityIntent(ActivityResource resource) :
		mResource(std::move(resource))
	{
	}

	inline const ActivityResource &ActivityIntent::GetResource() const
	{
		return mResource;
	}

	inline void ActivityIntent::SetResource(ActivityResource resource)
	{
		mResource = std::move(resource);
	}
}

#endif
