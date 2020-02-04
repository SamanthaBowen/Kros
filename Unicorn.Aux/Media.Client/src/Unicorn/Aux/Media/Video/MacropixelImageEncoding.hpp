#ifndef Unicorn_Aux_Media_Video_MacropixelImageEncoding_hpp
#define Unicorn_Aux_Media_Video_MacropixelImageEncoding_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "ImageEncoding.hpp"

namespace Unicorn::Aux::Media::Video
{
	enum class MacropixelImageEncoding :
		uint32_t
	{
		B8G8R8	= uint32_t(ImageEncoding::B8G8R8),
		UYVY	= uint32_t(ImageEncoding::UYVY),
		YUYV	= uint32_t(ImageEncoding::YUYV)
	};

	class MacropixelImageEncodingInfo
	{
		public:
			static std::optional<MacropixelImageEncodingInfo> TryGet(ImageEncoding encoding);

			MacropixelImageEncodingInfo(MacropixelImageEncoding encoding);

			constexpr operator MacropixelImageEncoding() const;
			constexpr operator ImageEncoding() const;

			constexpr size_t GetMacropixelDataSize() const;
			const boost::qvm::vec<size_t, 2> &GetMacropixelResolution() const;
			bool GetIsMacropixelPixel() const;
		private:
			MacropixelImageEncoding mEncoding;
			size_t mMacropixelSize;
			boost::qvm::vec<size_t, 2> mMacropixelResolution;
	};

	inline std::optional<MacropixelImageEncodingInfo> MacropixelImageEncodingInfo::TryGet(ImageEncoding encoding)
	{
		switch (encoding)
		{
			case ImageEncoding::B8G8R8:
			case ImageEncoding::UYVY:
			case ImageEncoding::YUYV:
				return MacropixelImageEncodingInfo(MacropixelImageEncoding(encoding));
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				return std::nullopt;
				break;
		}
	}

	inline MacropixelImageEncodingInfo::MacropixelImageEncodingInfo(MacropixelImageEncoding encoding) :
		mEncoding(encoding)
	{
		switch (mEncoding)
		{
			case MacropixelImageEncoding::B8G8R8:
				mMacropixelSize = 3;
				mMacropixelResolution = { 1, 1 };
				break;
			case MacropixelImageEncoding::UYVY:
			case MacropixelImageEncoding::YUYV:
				mMacropixelSize = 4;
				mMacropixelResolution = { 2, 1 };
				break;
		}
	}

	inline constexpr MacropixelImageEncodingInfo::operator MacropixelImageEncoding() const
	{
		return mEncoding;
	}

	inline constexpr MacropixelImageEncodingInfo::operator ImageEncoding() const
	{
		return ImageEncoding(mEncoding);
	}

	inline constexpr size_t MacropixelImageEncodingInfo::GetMacropixelDataSize() const
	{
		return mMacropixelSize;
	}

	inline const boost::qvm::vec<size_t, 2> &MacropixelImageEncodingInfo::GetMacropixelResolution() const
	{
		return mMacropixelResolution;
	}

	inline bool MacropixelImageEncodingInfo::GetIsMacropixelPixel() const
	{
		return
			X(mMacropixelResolution) == 1 and
			Y(mMacropixelResolution) == 1;
	}
}

#endif
