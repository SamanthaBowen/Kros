#ifndef Unicorn_Xr_Tests_MediaPlayer_Track_hpp
#define Unicorn_Xr_Tests_MediaPlayer_Track_hpp

#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Xr
{
namespace Tests
{
namespace MediaPlayer
{
	class Track
	{
		public:
			Track
			(
				Utils::Text::utf8 title,
				Utils::Text::utf8 artist,
				Utils::Text::utf8 album,
				double length
			);

			bool operator ==(const Track &rhs) const;
			bool operator !=(const Track &rhs) const;

			const Utils::Text::utf8 &GetTitle() const;
			const Utils::Text::utf8 &GetArtist() const;
			const Utils::Text::utf8 &GetAlbum() const;
			double GetLength() const;
		private:
			Utils::Text::utf8 Title;
			Utils::Text::utf8 Artist;
			Utils::Text::utf8 Album;
			double Length;
	};

	inline Track::Track
	(
		Utils::Text::utf8 title,
		Utils::Text::utf8 artist,
		Utils::Text::utf8 album,
		double length
	) :
		Title(std::move(title)),
		Artist(std::move(artist)),
		Album(std::move(album)),
		Length(length)
	{
	}

	inline bool Track::operator ==(const Track &rhs) const
	{
		return
			(Title == rhs.Title) &&
			(Artist == rhs.Artist) &&
			(Album == rhs.Album) &&
			(Length == rhs.Length);
	}

	inline bool Track::operator !=(const Track &rhs) const
	{
		return !(*this == rhs);
	}

	inline const Utils::Text::utf8 &Track::GetTitle() const
	{
		return Title;
	}

	inline const Utils::Text::utf8 &Track::GetArtist() const
	{
		return Artist;
	}

	inline const Utils::Text::utf8 &Track::GetAlbum() const
	{
		return Album;
	}

	inline double Track::GetLength() const
	{
		return Length;
	}
}
}
}
}

#endif
