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

#ifndef Kros_Aux_Media_Video_VideoFormat_hpp
#define Kros_Aux_Media_Video_VideoFormat_hpp

#include "Kros/Aux/Media/StreamFormat.hpp"
#include "Kros/Aux/Media/InitialStreamFormat.hpp"
#include "VideoEncoding.hpp"

namespace Kros::Aux::Media::Video
{
	//! \brief Base class of StreamFormats for video.
	class VideoFormat :
		public StreamFormat
	{
		public:
			virtual ~VideoFormat() = default;

			virtual Utils::poly_flyweight<StreamFormat> GetElementFormat(Element element) const override final;
			Utils::poly_flyweight<VideoEncoding> GetEncoding() const;
		protected:
			VideoFormat(std::unordered_set<Utils::poly_flyweight<MessageFormat>> &&messageFormats);
		private:
			virtual Utils::poly_flyweight<StreamEncoding> GetEncodingStreamImpl() const override final;
			virtual Utils::poly_flyweight<VideoEncoding> GetEncodingVideoImpl() const = 0;
	};

	inline VideoFormat::VideoFormat(std::unordered_set<Utils::poly_flyweight<MessageFormat>> &&messageFormats) :
		StreamFormat(std::move(messageFormats))
	{
	}

	inline Utils::poly_flyweight<VideoEncoding> VideoFormat::GetEncoding() const
	{
		return GetEncodingVideoImpl();
	}

	inline Utils::poly_flyweight<StreamFormat> VideoFormat::GetElementFormat(Element element) const
	{
		if (element == Element::Video)
			return *this;
		else
			return InitialStreamFormat();
	}

	inline Utils::poly_flyweight<StreamEncoding> VideoFormat::GetEncodingStreamImpl() const
	{
		return GetEncodingVideoImpl();
	}
}

#endif
