#ifndef Unicorn_Xr_Tests_MediaPlayer_PlaylistTable_hpp
#define Unicorn_Xr_Tests_MediaPlayer_PlaylistTable_hpp

#include "Playlist.hpp"
#include "Player.hpp"
#include "Unicorn/Xr/Widgets/Features/Table.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Tests
{
namespace MediaPlayer
{
	class PlaylistTable :
		public Widgets::Features::Table<std::shared_ptr<Playlist>>
	{
		public:
			PlaylistTable(std::shared_ptr<Sources::Source<std::shared_ptr<Player>>> playerSource);
		private:
			Sources::WrapperSource<std::shared_ptr<Player>> mPlayerSource;

			void HandlePlayerChanged
			(
				const std::optional<std::shared_ptr<Player>> &oldPlayer,
				const std::optional<std::shared_ptr<Player>> &newPlayer
			);
	};
}
}
}
}

#endif
