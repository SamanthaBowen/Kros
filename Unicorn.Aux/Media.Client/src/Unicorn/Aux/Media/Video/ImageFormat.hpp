#ifndef Unicorn_Aux_Media_Video_BufferFormat_hpp
#define Unicorn_Aux_Media_Video_BufferFormat_hpp

#include <optional>
#include <unordered_map>
#include <vector>

#include <boost/qvm/vec.hpp>

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Aux/Graphics/Colors/IccProfile.hpp>

#include "ImageEncoding.hpp"

namespace Unicorn::Aux::Media::Video
{
	/*!
		\brief An image format for frames and fields.
	*/
	class ImageFormat
	{
		public:
			struct PlaneFormat
			{
				std::optional<size_t> RowDataSize;

				bool operator ==(const PlaneFormat &rhs) const;
				size_t hash_code() const;
			};

			static ImageFormat GetRgbFormat
			(
				RgbImageEncoding encoding,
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
				std::vector<PlaneFormat> &&planes
			);

			bool operator ==(const ImageFormat &rhs) const;
			size_t hash_code() const;

			const boost::qvm::vec<uint32_t, 2> &GetResolution() const;
			ImageEncoding GetEncoding() const;
			const std::shared_ptr<const Graphics::Colors::IccProfile> &GetColorspace() const;
			const std::vector<PlaneFormat> &GetPlanes() const;
		private:
			boost::qvm::vec<uint32_t, 2> mResolution;
			ImageEncoding mEncoding;
			std::shared_ptr<const Graphics::Colors::IccProfile> mColorspace;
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

	inline ImageFormat::ImageFormat
	(
		boost::qvm::vec<uint32_t, 2> resolution,
		ImageEncoding encoding,
		const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace,
		std::vector<ImageFormat::PlaneFormat> &&planes
	) :
		mResolution(resolution),
		mEncoding(encoding),
		mColorspace(colorspace),
		mPlanes(move(planes))
	{
	}

	inline bool ImageFormat::operator ==(const ImageFormat &rhs) const
	{
		return
			(mResolution == rhs.mResolution) and
			(mEncoding == rhs.mEncoding) and
			(mColorspace == rhs.mColorspace) and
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
				mPlanes
			);
	}

	inline const boost::qvm::vec<uint32_t, 2> &ImageFormat::GetResolution() const
	{
		return mResolution;
	}

	inline ImageEncoding ImageFormat::GetEncoding() const
	{
		return mEncoding;
	}

	inline const std::shared_ptr<const Graphics::Colors::IccProfile> &ImageFormat::GetColorspace() const
	{
		return mColorspace;
	}

	inline const std::vector<ImageFormat::PlaneFormat> &ImageFormat::GetPlanes() const
	{
		return mPlanes;
	}

	inline size_t hash_value(const ImageFormat &obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::Video::ImageFormat::PlaneFormat>
	{
		size_t operator()(const Unicorn::Aux::Media::Video::ImageFormat::PlaneFormat &obj) const
		{
			return obj.hash_code();
		}
	};

	template <>
	struct hash<Unicorn::Aux::Media::Video::ImageFormat>
	{
		size_t operator()(const Unicorn::Aux::Media::Video::ImageFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
