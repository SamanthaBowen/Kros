#ifndef Unicorn_Sdk_Simulator_Mockups_MediaControl_Track_hpp
#define Unicorn_Sdk_Simulator_Mockups_MediaControl_Track_hpp

#include <chrono>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn::Sdk::Simulator::Mockups::MediaControl
{
	//! \brief Mockup track object.
	class Track
	{
		public:
			Track
			(
				Utils::Text::utf8 title,
				Utils::Text::utf8 artist,
				Utils::Text::utf8 album,
				std::chrono::duration<double> length
			);

			bool operator ==(const Track &rhs) const;
			bool operator !=(const Track &rhs) const;

			const Utils::Text::utf8 &GetTitle() const;
			const Utils::Text::utf8 &GetArtist() const;
			const Utils::Text::utf8 &GetAlbum() const;
			std::chrono::duration<double> GetLength() const;
		private:
			Utils::Text::utf8 Title;
			Utils::Text::utf8 Artist;
			Utils::Text::utf8 Album;
			std::chrono::duration<double> Length;
	};

	inline Track::Track
	(
		Utils::Text::utf8 title,
		Utils::Text::utf8 artist,
		Utils::Text::utf8 album,
		std::chrono::duration<double> length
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

	inline std::chrono::duration<double> Track::GetLength() const
	{
		return Length;
	}
}

#endif
