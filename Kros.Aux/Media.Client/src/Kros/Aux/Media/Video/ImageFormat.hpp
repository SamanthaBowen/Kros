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

#ifndef Kros_Aux_Media_Video_ImageFormat_hpp
#define Kros_Aux_Media_Video_ImageFormat_hpp

#include <optional>
#include <unordered_map>
#include <vector>

#include <boost/qvm/vec.hpp>

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Aux/Graphics/Colors/IccProfile.hpp>

#include "ImageEncoding.hpp"
#include "AlphaBlending.hpp"

namespace Kros::Aux::Media::Video
{
	//! \brief An image format for frames and fields.
	class ImageFormat
	{
		public:
			struct PlaneFormat
			{
				std::optional<size_t> MacropixelDataSize;
				std::optional<boost::qvm::vec<size_t, 2>> MacropixelResolution;
				std::optional<size_t> RowDataSize;
				std::optional<size_t> DataSize;

				std::optional<size_t> PixelDataSize;

				bool operator ==(const PlaneFormat &rhs) const;
				size_t hash_code() const;
			};

			static ImageFormat GetFormat
			(
				ImageEncoding encoding,
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace,
				AlphaBlending alphaBlending
			);

			static ImageFormat GetUyvyFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
			);

			static ImageFormat GetYuyvFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
			);

			static ImageFormat GetMjpegFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
			);

			// TODO: Ideally, we shouldn't need to take the `planes` parameter.
			ImageFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				ImageEncoding encoding,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace,
				AlphaBlending alphaBlending,
				std::vector<PlaneFormat> &&planes
			);

			bool operator ==(const ImageFormat &rhs) const;
			size_t hash_code() const;

			boost::qvm::vec<uint32_t, 2> GetResolution() const;
			uint32_t GetWidth() const;
			uint32_t GetHeight() const;
			size_t GetPixelCount() const;
			// TODO: size_t GetMipmapCount() const; Mipmap count will be 1 in virtually all 3D-rendering contexts.
			ImageEncoding GetEncoding() const;
			const std::shared_ptr<const Graphics::Colors::IccProfile> &GetColorspace() const;
			AlphaBlending GetAlphaBlending() const;

			const size_t GetPlanesCount() const;
			const std::vector<PlaneFormat> &GetPlanes() const;
			const PlaneFormat &GetPlane(size_t index) const;
		private:
			boost::qvm::vec<uint32_t, 2> mResolution;
			ImageEncoding mEncoding;
			std::shared_ptr<const Graphics::Colors::IccProfile> mColorspace;
			AlphaBlending mAlphaBlending;
			std::vector<ImageFormat::PlaneFormat> mPlanes;
	};

	inline bool ImageFormat::PlaneFormat::operator ==(const PlaneFormat &rhs) const
	{
		return
			(RowDataSize == rhs.RowDataSize);
	}

	inline size_t ImageFormat::PlaneFormat::hash_code() const
	{
		return
			std::hash<decltype(RowDataSize)>()(RowDataSize);
	}

	inline bool ImageFormat::operator ==(const ImageFormat &rhs) const
	{
		return
			(mResolution == rhs.mResolution) and
			(mEncoding == rhs.mEncoding) and
			(mColorspace == rhs.mColorspace) and
			(mAlphaBlending == rhs.mAlphaBlending) and
			(mPlanes == rhs.mPlanes);
	}

	inline size_t ImageFormat::hash_code() const
	{
		return
			Utils::combined_hash
			(
				X(mResolution),
				Y(mResolution),
				mEncoding,
				mColorspace,
				mAlphaBlending,
				mPlanes
			);
	}

	inline boost::qvm::vec<uint32_t, 2> ImageFormat::GetResolution() const
	{
		return mResolution;
	}

	inline uint32_t ImageFormat::GetWidth() const
	{
		return X(mResolution);
	}

	inline uint32_t ImageFormat::GetHeight() const
	{
		return Y(mResolution);
	}

	inline size_t ImageFormat::GetPixelCount() const
	{
		return X(mResolution)*Y(mResolution);
	}

	inline ImageEncoding ImageFormat::GetEncoding() const
	{
		return mEncoding;
	}

	inline const std::shared_ptr<const Graphics::Colors::IccProfile> &ImageFormat::GetColorspace() const
	{
		return mColorspace;
	}

	inline AlphaBlending ImageFormat::GetAlphaBlending() const
	{
		return mAlphaBlending;
	}

	inline const size_t ImageFormat::GetPlanesCount() const
	{
		return mPlanes.size();
	}

	inline const std::vector<ImageFormat::PlaneFormat> &ImageFormat::GetPlanes() const
	{
		return mPlanes;
	}
	
	inline const ImageFormat::PlaneFormat &ImageFormat::GetPlane(size_t index) const
	{
		return mPlanes.at(index);
	}

	inline size_t hash_value(const ImageFormat &obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Media::Video::ImageFormat::PlaneFormat>
	{
		size_t operator()(const Kros::Aux::Media::Video::ImageFormat::PlaneFormat &obj) const
		{
			return obj.hash_code();
		}
	};

	template <>
	struct hash<Kros::Aux::Media::Video::ImageFormat>
	{
		inline size_t operator()(const Kros::Aux::Media::Video::ImageFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
