#ifndef Unicorn_Aux_Media_Video_BufferFormat_hpp
#define Unicorn_Aux_Media_Video_BufferFormat_hpp

#include <optional>
#include <unordered_map>
#include <vector>
#include <boost/qvm/vec.hpp>

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Aux/Graphics/Colors/IccProfile.hpp>

namespace Unicorn::Aux::Media::Video
{
	/*!
		\brief An intraframe encoding scheme that can either be used for whole frames for interlaced fields.

		Values match conventional FourCC values.
	*/
	enum class BufferEncoding :
		uint32_t
	{
		// TODO: Are these values going to be wrong in big-endian mode?
		UYVY	= 0x59'56'59'55,	//!< \brief 2 Pixels = 4 Bytes =  U Y0  V Y1 (FourCC: UYVY)
		YUYV	= 0x56'59'55'59,	//!< \brief 2 Pixels = 4 Bytes = Y0  U Y1  V (FourCC: YUYV)
		// TODO: Packed RGB Formats
		Mjpeg	= 0x47'45'50'4A,	//!< \brief Motion JPEG (FourCC: MJPG)
	};

	/*!
		\brief A format for picture buffers for frames and fields.
	*/
	class BufferFormat
	{
		public:
			struct PlaneFormat
			{
				std::optional<size_t> LineDataSize;

				PlaneFormat(std::optional<size_t> lineDataSize);
				PlaneFormat(const PlaneFormat &other) = default;

				bool operator ==(const PlaneFormat &rhs) const;
				size_t hash_code() const;
			};

			static BufferFormat GetMjpegFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
			);

			// TODO: Ideally, we shouldn't need to take the `planes` parameter.
			BufferFormat
			(
				boost::qvm::vec<uint32_t, 2> resolution,
				BufferEncoding encoding,
				const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace,
				std::vector<PlaneFormat> &&planes
			);

			bool operator ==(const BufferFormat &rhs) const;
			size_t hash_code() const;

			const boost::qvm::vec<uint32_t, 2> &GetResolution() const;
			BufferEncoding GetEncoding() const;
			const std::shared_ptr<const Graphics::Colors::IccProfile> &GetColorspace() const;
			const std::vector<PlaneFormat> &GetPlanes() const;
		private:
			boost::qvm::vec<uint32_t, 2> mResolution;
			BufferEncoding mEncoding;
			std::shared_ptr<const Graphics::Colors::IccProfile> mColorspace;
			std::vector<BufferFormat::PlaneFormat> mPlanes;
	};

	inline BufferFormat::PlaneFormat::PlaneFormat(std::optional<size_t> lineDataSize) :
		LineDataSize(lineDataSize)
	{
	}

	inline bool BufferFormat::PlaneFormat::operator ==(const PlaneFormat &rhs) const
	{
		return
			(LineDataSize == rhs.LineDataSize);
	}

	inline size_t BufferFormat::PlaneFormat::hash_code() const
	{
		return
			std::hash<decltype(LineDataSize)>()(LineDataSize);
	}

	inline BufferFormat BufferFormat::GetMjpegFormat
	(
		boost::qvm::vec<uint32_t, 2> resolution,
		const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace
	)
	{
		return
			BufferFormat
			(
				resolution,
				BufferEncoding::Mjpeg,
				colorspace,
				{ PlaneFormat(std::nullopt) }
			);
	}

	inline BufferFormat::BufferFormat
	(
		boost::qvm::vec<uint32_t, 2> resolution,
		BufferEncoding encoding,
		const std::shared_ptr<const Graphics::Colors::IccProfile> &colorspace,
		std::vector<BufferFormat::PlaneFormat> &&planes
	) :
		mResolution(resolution),
		mEncoding(encoding),
		mColorspace(colorspace),
		mPlanes(move(planes))
	{
	}

	inline bool BufferFormat::operator ==(const BufferFormat &rhs) const
	{
		return
			(mResolution == rhs.mResolution) and
			(mEncoding == rhs.mEncoding) and
			(mColorspace == rhs.mColorspace) and
			(mPlanes == rhs.mPlanes);
	}

	inline size_t BufferFormat::hash_code() const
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

	inline const boost::qvm::vec<uint32_t, 2> &BufferFormat::GetResolution() const
	{
		return mResolution;
	}

	inline BufferEncoding BufferFormat::GetEncoding() const
	{
		return mEncoding;
	}

	inline const std::shared_ptr<const Graphics::Colors::IccProfile> &BufferFormat::GetColorspace() const
	{
		return mColorspace;
	}

	inline const std::vector<BufferFormat::PlaneFormat> &BufferFormat::GetPlanes() const
	{
		return mPlanes;
	}

	inline size_t hash_value(const BufferFormat &obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::Video::BufferFormat::PlaneFormat>
	{
		size_t operator()(const Unicorn::Aux::Media::Video::BufferFormat::PlaneFormat &obj) const
		{
			return obj.hash_code();
		}
	};

	template <>
	struct hash<Unicorn::Aux::Media::Video::BufferFormat>
	{
		size_t operator()(const Unicorn::Aux::Media::Video::BufferFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
