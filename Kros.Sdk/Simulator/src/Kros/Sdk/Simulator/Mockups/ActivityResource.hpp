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

#ifndef Kros_Sdk_Simulator_Mockups_ActivityResource_hpp
#define Kros_Sdk_Simulator_Mockups_ActivityResource_hpp

#include <vector>
#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Sdk::Simulator::Mockups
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
