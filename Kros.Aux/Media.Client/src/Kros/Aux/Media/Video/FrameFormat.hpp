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

#ifndef Kros_Aux_Media_Video_FrameFormat_hpp
#define Kros_Aux_Media_Video_FrameFormat_hpp

#include <typeindex>
#include <typeinfo>
#include <boost/flyweight.hpp>
#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Aux/Media/MessageFormat.hpp"
#include "ImageFormat.hpp"
#include "StereoFormat.hpp"

namespace Kros::Aux::Media::Video
{
	class Frame;

	//! \brief Represents a format of a Frame.
	class FrameFormat :
		public detail::MessageFormat_<Frame>
	{
		public:
			static FrameFormat GetFormat
			(
				ImageEncoding encoding,
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace,
				AlphaBlending alphaBlending
			);

			static FrameFormat GetUyvyFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
			);

			static FrameFormat GetYuyvFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
			);

			static FrameFormat GetMjpegFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
			);

			FrameFormat(StereoFormat stereoFormat, boost::flyweight<ImageFormat> imageFormat);
			FrameFormat(StereoFormat stereoFormat, const ImageFormat& imageFormat);
			FrameFormat(const boost::flyweight<ImageFormat>& imageFormat);
			FrameFormat(const ImageFormat& imageFormat);

			virtual bool equals(const MessageFormat &other) const override;
			virtual size_t hash_code() const override;
			virtual MessageFormat *clone() const& override;

			const StereoFormat& GetStereoFormat() const;
			const boost::flyweight<ImageFormat>& GetImageFormat() const;

			Utils::enum_set<StereoChannel> GetStereoChannels() const;
		private:
			StereoFormat mStereoFormat;
			boost::flyweight<ImageFormat> mImageFormat;
	};
}

#include "Frame.hpp"

namespace Kros::Aux::Media::Video
{
	inline FrameFormat::FrameFormat(StereoFormat stereoFormat, boost::flyweight<ImageFormat> imageFormat) :
		mStereoFormat(std::move(stereoFormat)),
		mImageFormat(std::move(imageFormat))
	{
	}

	inline FrameFormat::FrameFormat(const boost::flyweight<ImageFormat>& imageFormat) :
		FrameFormat(StereoFormat::GetMonoFormat(imageFormat.get().GetResolution()), imageFormat)
	{
	}

	inline FrameFormat::FrameFormat(StereoFormat stereoFormat, const ImageFormat& imageFormat) :
		FrameFormat(std::move(stereoFormat), boost::flyweight<ImageFormat>(imageFormat))
	{
	}

	inline FrameFormat::FrameFormat(const ImageFormat& imageFormat) :
		FrameFormat(boost::flyweight<ImageFormat>(imageFormat))
	{
	}

	inline bool FrameFormat::equals(const MessageFormat &other) const
	{
		if (const auto otherF = dynamic_cast<const FrameFormat *>(&other))
		{
			return
				mStereoFormat == otherF->mStereoFormat and
				mImageFormat == otherF->mImageFormat;
		}
		else
			return false;
	}

	inline size_t FrameFormat::hash_code() const
	{
		return
			Utils::combined_hash
			(
				std::type_index(typeid(FrameFormat)),
				mStereoFormat,
				mImageFormat
			);
	}

	inline MessageFormat *FrameFormat::clone() const&
	{
		return new FrameFormat(*this);
	}

	inline const StereoFormat& FrameFormat::GetStereoFormat() const
	{
		return mStereoFormat;
	}

	inline const boost::flyweight<ImageFormat>& FrameFormat::GetImageFormat() const
	{
		return mImageFormat;
	}

	inline Utils::enum_set<StereoChannel> FrameFormat::GetStereoChannels() const
	{
		return GetStereoFormat().GetChannels();
	}

	inline size_t hash_value(const FrameFormat &obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Media::Video::FrameFormat>
	{
		size_t operator()(const Kros::Aux::Media::Video::FrameFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
