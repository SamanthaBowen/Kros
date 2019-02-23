#ifndef Unicorn_Aux_Media_Video_BufferEncoding_hpp
#define Unicorn_Aux_Media_Video_BufferEncoding_hpp

#include <stdexcept>

namespace Unicorn::Aux::Media::Video
{
	constexpr uint32_t GetFourccCode(const char (&name)[5])
	{
		if (name[4] != '\0')
			throw std::invalid_argument("FourCC name must be a 4-codeunit string.");

		// TODO: Are the result going to be wrong in big-endian mode?
		return
			(uint8_t(name[0]) << 0) |
			(uint8_t(name[1]) << 8) |
			(uint8_t(name[2]) << 16) |
			(uint8_t(name[3]) << 24);
	}

	/*!
		\brief An intraframe encoding scheme that can either be used for whole frames for interlaced fields.

		Values match conventional FourCC values.
	*/
	enum class BufferEncoding :
		uint32_t
	{
		// YUV Formats
		UYVY	= GetFourccCode("UYVY"),	//!< \brief 2 Pixels = 4 Bytes =  U Y0  V Y1
		YUYV	= GetFourccCode("YUYV"),	//!< \brief 2 Pixels = 4 Bytes = Y0  U Y1  V

		// Packed RGB Formats
		B8G8R8	= GetFourccCode("BGR3"),	//!< \brief 1 Pixel = 3 Bytes = B G R
		// TODO: More Packed RGB Formats

		// Compressed Formats
		Jpeg	= GetFourccCode("JPEG"),	//!< \brief JPEG
		Mjpeg	= GetFourccCode("MPJG"),	//!< \brief Motion JPEG
	};

	enum class RgbBufferEncoding :
		uint32_t
	{
		B8G8R8	= uint32_t(BufferEncoding::B8G8R8),
	};
}

#endif
