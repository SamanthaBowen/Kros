#ifndef Unicorn_Xr_Tests_MediaPlaylistTable_hpp
#define Unicorn_Xr_Tests_MediaPlaylistTable_hpp

#include "Unicorn/Xr/Widgets/Features/Table.hpp"

namespace Unicorn
{
	namespace Xr
	{
		namespace Tests
		{
			struct Track
			{
				Utils::Text::utf8 Title;
				Utils::Text::utf8 Artist;
				Utils::Text::utf8 Album;
				double Length;
			};

			class MediaPlaylistTable :
				public Widgets::Features::Table<std::vector<Track>>
			{
				public:
					MediaPlaylistTable();
			};
		}
	}
}

#endif
