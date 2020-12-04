#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityIntent_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityIntent_hpp

#include <vector>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn::Sdk::Simulator::Mockups
{
	//! \brief Represents an Activity's intent, specifically including the resource to target.
	class ActivityIntent
	{
		public:
			ActivityIntent();
			ActivityIntent(std::vector<Utils::Text::utf8> resource);

			//! \brief Get the resource path as a list of path segments.
			const std::vector<Utils::Text::utf8> &GetResource() const;
			
			void SetResource(std::vector<Utils::Text::utf8> resource);
		private:
			std::vector<Utils::Text::utf8> mResource;
	};

	inline ActivityIntent::ActivityIntent(std::vector<Utils::Text::utf8> resource) :
		mResource(move(resource))
	{
	}

	inline const std::vector<Utils::Text::utf8> &ActivityIntent::GetResource() const
	{
		return mResource;
	}

	inline void ActivityIntent::SetResource(std::vector<Utils::Text::utf8> resource)
	{
		mResource = std::move(resource);
	}
}

#endif
