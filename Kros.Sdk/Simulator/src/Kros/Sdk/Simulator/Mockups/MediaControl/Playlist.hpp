#ifndef Unicorn_Sdk_Simulator_Mockups_MediaControl_Playlist_hpp
#define Unicorn_Sdk_Simulator_Mockups_MediaControl_Playlist_hpp

#include <Unicorn/Utils/ObservableContainers/observable_list.hpp>

#include "../ActivityResource.hpp"
#include "Track.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::MediaControl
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
