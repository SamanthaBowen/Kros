#ifndef Kros_Sdk_Simulator_Mockups_MediaControl_Track_hpp
#define Kros_Sdk_Simulator_Mockups_MediaControl_Track_hpp

#include <chrono>
#include <filesystem>
#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Sdk::Simulator::Mockups::MediaControl
{
	class Player;

	namespace detail
	{
		class TrackImpl;
	}

	//! \brief Mockup track object.
	class Track
	{
		friend Player;

		public:
			Track(std::filesystem::path filePath);
			~Track();

			bool operator ==(const Track &rhs) const;
			bool operator !=(const Track &rhs) const;

			Utils::Text::utf8 GetTitle() const;
			Utils::Text::utf8 GetArtist() const;
			Utils::Text::utf8 GetAlbum() const;
			std::chrono::duration<double> GetLength() const;
		private:
			std::shared_ptr<detail::TrackImpl> mImpl;
	};

	inline bool Track::operator ==(const Track &rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool Track::operator !=(const Track &rhs) const
	{
		return !(*this == rhs);
	}
}

#endif
