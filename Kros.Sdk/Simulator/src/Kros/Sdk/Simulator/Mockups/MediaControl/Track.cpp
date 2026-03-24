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

#include "Track.hpp"

#include <future>

#include "detail/Vlc.hpp"
#include "detail/TrackImpl.hpp"

using namespace std;
using namespace std::chrono;
using namespace Kros::Utils::Text;
using namespace Kros::Sdk::Simulator::Mockups::MediaControl;
using namespace Kros::Sdk::Simulator::Mockups::MediaControl::detail;

TrackImpl::TrackImpl(filesystem::path filePath) :
	Vlc(libvlc_media_new_path(GetVlcInstance(), filePath.c_str()))
{
	promise<void> parsedPromise;
	future<void> parsed = parsedPromise.get_future();
	const libvlc_callback_t handleParsed =
		[] (const libvlc_event_t* e, void* data)
		{
			static_cast<promise<void>*>(data)->set_value();
		};

	const auto eventManager = libvlc_media_event_manager(Vlc);

	libvlc_event_attach(eventManager, libvlc_MediaParsedChanged, handleParsed, &parsedPromise);
	libvlc_media_parse_with_options(Vlc, libvlc_media_parse_network, 0);
	parsed.get();
	libvlc_event_detach(eventManager, libvlc_MediaParsedChanged, handleParsed, &parsedPromise);

	if (libvlc_media_get_parsed_status(Vlc) != libvlc_media_parsed_status_done)
		throw runtime_error("Failed to parse media track.");
}

TrackImpl::~TrackImpl()
{
	libvlc_media_release(Vlc);
}

Track::Track(filesystem::path filePath) :
	mImpl(make_shared<TrackImpl>(move(filePath)))
{
}

Track::~Track()
{
}

utf8 Track::GetTitle() const
{
	if (const auto str = libvlc_media_get_meta(mImpl->Vlc, libvlc_meta_Title))
		return str;
	else
		return "";
}

utf8 Track::GetArtist() const
{
	if (const auto str = libvlc_media_get_meta(mImpl->Vlc, libvlc_meta_Artist))
		return str;
	else
		return "";
}

utf8 Track::GetAlbum() const
{
	if (const auto str = libvlc_media_get_meta(mImpl->Vlc, libvlc_meta_Album))
		return str;
	else
		return "";
}

duration<double> Track::GetLength() const
{
	return duration_cast<duration<double>>(milliseconds(libvlc_media_get_duration(mImpl->Vlc)));
}
