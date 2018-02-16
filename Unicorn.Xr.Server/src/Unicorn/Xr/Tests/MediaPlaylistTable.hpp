#ifndef Unicorn_Xr_Tests_MediaPlaylistTable_hpp
#define Unicorn_Xr_Tests_MediaPlaylistTable_hpp

#include <Unicorn/Utils/ObservableContainers/observable_vector.hpp>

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

				inline bool operator ==(const Track &rhs) const
				{
					return
						(Title == rhs.Title) &&
						(Artist == rhs.Artist) &&
						(Album == rhs.Album) &&
						(Length == rhs.Length);
				}

				inline bool operator <(const Track &rhs) const
				{
					if (Title < rhs.Title)
						return true;
					else if (Title == rhs.Title)
					{
						if (Artist < rhs.Artist)
							return true;
						else if (Artist == rhs.Artist)
						{
							if (Album < rhs.Album)
								return true;
							else if (Album == rhs.Album)
								return (Length < rhs.Length);
						}
					}

					return false;
				}
			};

			class MediaPlaylistTable :
				public Widgets::Features::Table<Utils::ObservableContainers::observable_vector<Track>*>
			{
				public:
					MediaPlaylistTable();
			};
		}
	}
}

#endif
