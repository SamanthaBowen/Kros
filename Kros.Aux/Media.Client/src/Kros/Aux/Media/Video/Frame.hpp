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

#ifndef Kros_Aux_Media_Video_Frame_hpp
#define Kros_Aux_Media_Video_Frame_hpp

#include <memory>
#include <Kros/Utils/Poly/poly_flyweight.hpp>

#include "Kros/Aux/Media/Message.hpp"
#include "Image.hpp"
#include "Subimage.hpp"
#include "FrameFormat.hpp"

namespace Kros::Aux::Media::Video
{
	//! \brief A video Message that holds a complete video frame.
	class Frame :
		public Media::Message
	{
		public:
			using Format = FrameFormat;
			static constexpr const Element Element = Element::Video;

			Frame(const Frame &other) = default;
			Frame(Frame &&other) = default;
			Frame(const Utils::poly_flyweight<Format> &format);

			Frame &operator =(const Frame &frame) = default;
			Frame &operator =(Frame &&frame) = default;

			virtual Message *clone() const& override;
			virtual Message *clone() && override;

			const Utils::poly_flyweight<Format> &GetFormat() const;
			
			Utils::array_proxy<Image> GetImages();
			Utils::array_view<Image> GetImages() const;
			size_t GetImageCount() const;
			Image &GetImage(size_t index);
			const Image &GetImage(size_t index) const;

			Utils::enum_set<StereoChannel> GetStereoChannels() const;
			Subimage GetSubimage(StereoChannel channel);
			ConstSubimage GetSubimage(StereoChannel channel) const;
		private:
			Utils::poly_flyweight<Format> mFormat;
			std::vector<Image> mImages;

			virtual Utils::poly_flyweight<MessageFormat> GetFormatImpl() const override final;
	};

	inline Message *Frame::clone() const&
	{
		return new Frame(*this);
	}

	inline Message *Frame::clone() &&
	{
		return new Frame(std::move(*this));
	}

	inline const Utils::poly_flyweight<Frame::Format> &Frame::GetFormat() const
	{
		return mFormat;
	}

	inline Utils::poly_flyweight<MessageFormat> Frame::GetFormatImpl() const
	{
		return GetFormat();
	}
	
	inline Utils::array_proxy<Image> Frame::GetImages()
	{
		return Utils::array_proxy<Image>(mImages.data(), mImages.size());
	}

	inline Utils::array_view<Image> Frame::GetImages() const
	{
		return Utils::array_view<Image>(mImages.data(), mImages.size());
	}

	inline size_t Frame::GetImageCount() const
	{
		return mImages.size();
	}

	inline Image &Frame::GetImage(size_t index)
	{
		return mImages.at(index);
	}

	inline const Image &Frame::GetImage(size_t index) const
	{
		return mImages.at(index);
	}
	
	inline Utils::enum_set<StereoChannel> Frame::GetStereoChannels() const
	{
		return mFormat.get().GetStereoChannels();
	}
}

#endif
