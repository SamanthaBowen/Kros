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

#ifndef Kros_Sdk_Simulator_Mockups_MediaControl_Playlist_hpp
#define Kros_Sdk_Simulator_Mockups_MediaControl_Playlist_hpp

#include <Kros/Utils/ObservableContainers/observable_list.hpp>

#include "../ActivityResource.hpp"
#include "Track.hpp"

namespace Kros::Sdk::Simulator::Mockups::MediaControl
{
	//! \brief Mutable media track playlist.
	class Playlist :
		public Utils::ObservableContainers::observable_list<Track>
	{
		public:
			Playlist(ActivityResource resource);

			template <typename Iter>
			Playlist(ActivityResource resource, Iter &&tracksBegin, Iter &&tracksEnd);

			const ActivityResource &GetResource() const;
		private:
			ActivityResource mResource;
	};

	inline Playlist::Playlist(ActivityResource resource) :
		mResource(std::move(resource))
	{
	}

	template <typename Iter>
	inline Playlist::Playlist(ActivityResource resource, Iter &&tracksBegin, Iter &&tracksEnd) :
		observable_list<Track>(std::forward<Iter>(tracksBegin), std::forward<Iter>(tracksEnd)),
		mResource(std::move(resource))
	{
	}
}

#endif
