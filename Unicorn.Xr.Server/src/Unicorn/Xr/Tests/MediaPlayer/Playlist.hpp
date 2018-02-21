#ifndef Unicorn_Xr_Tests_MediaPlayer_Playlist_hpp
#define Unicorn_Xr_Tests_MediaPlayer_Playlist_hpp

#include <Unicorn/Utils/ObservableContainers/observable_list.hpp>

#include "Track.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Tests
{
namespace MediaPlayer
{
	class Playlist :
		public Utils::ObservableContainers::observable_list<Track>
	{
	};
}
}
}
}

#endif
