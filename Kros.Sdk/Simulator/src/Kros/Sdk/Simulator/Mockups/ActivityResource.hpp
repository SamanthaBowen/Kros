#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityResource_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityResource_hpp

#include <vector>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn::Sdk::Simulator::Mockups
{
	class ActivityResource
	{
		public:
			ActivityResource(const ActivityResource &other) = default;
			ActivityResource(ActivityResource &&other) = default;

			ActivityResource(std::initializer_list<Utils::Text::utf8> pathSegments);
			ActivityResource(std::vector<Utils::Text::utf8> pathSegments);

			ActivityResource &operator =(const ActivityResource &rhs) = default;
			ActivityResource &operator =(ActivityResource &&rhs) = default;

			const std::vector<Utils::Text::utf8> &GetPathSegments() const;
		private:
			std::vector<Utils::Text::utf8> mPathSegments;
	};

	inline ActivityResource::ActivityResource(std::initializer_list<Utils::Text::utf8> pathSegments) :
		mPathSegments(std::move(pathSegments))
	{
	}

	inline ActivityResource::ActivityResource(std::vector<Utils::Text::utf8> pathSegments) :
		mPathSegments(std::move(pathSegments))
	{
	}

	inline const std::vector<Utils::Text::utf8> &ActivityResource::GetPathSegments() const
	{
		return mPathSegments;
	}
}

#endif
