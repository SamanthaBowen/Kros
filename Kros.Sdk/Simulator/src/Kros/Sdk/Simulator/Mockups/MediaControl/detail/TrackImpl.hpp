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

#ifndef Kros_Sdk_Simulator_Mockups_MediaControl_detail_TrackImpl_hpp
#define Kros_Sdk_Simulator_Mockups_MediaControl_detail_TrackImpl_hpp

#include <vlc/vlc.h>

namespace Kros::Sdk::Simulator::Mockups::MediaControl::detail
{
	class TrackImpl
	{
		public:
			libvlc_media_t* Vlc;

			TrackImpl(std::filesystem::path filePath);
			~TrackImpl();
	};
}

#endif
