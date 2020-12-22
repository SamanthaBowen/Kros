#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityIntent_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityIntent_hpp

#include "ActivityResource.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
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
