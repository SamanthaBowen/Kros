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
