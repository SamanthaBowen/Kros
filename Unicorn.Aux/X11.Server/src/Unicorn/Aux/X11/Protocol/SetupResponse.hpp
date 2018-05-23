#ifndef Unicorn_Aux_X11_Protocol_SetupResponse_hpp
#define Unicorn_Aux_X11_Protocol_SetupResponse_hpp

#include <optional>
#include <string>
#include <boost/endian/conversion.hpp>

#include "Unicorn/Aux/X11/KeyCode.hpp"
#include "Unicorn/Aux/X11/Version.hpp"

#include "Unicorn/Aux/X11/LowProtocol/Blob.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;
	class TrueServer;

	namespace LowProtocol
	{
		class BlobReader;
	}

	namespace Protocol
	{
		enum class SetupResult :
			uint8_t
		{
			Failed = 0,
			Success = 1,
			Authenticate = 2,
		};

		enum class BitEndian
		{
			LeastSignificantFirst,
			MostSignificantFirst,
		};

		/*!
			X11 Format of Header:
				uint8 Result
				string (len: uint8) Pad0
				uint16 Version.Major
				uint16 Version.Minor
				uitn16 AdditionalWordCount
			X11 Format of Success Contents:
				uint32 Release
				uint32 ResourceIdBase
				uint32 ResourceIdMask
				uint32 MotionBufferSize
				string (len: uint16) Vendor
				uint16 MaxRequestWordCount
				LISTofSCREEN? (len : uint8) Roots
				LISTofFORMAT? (len : uint8) PixmapFormats
				? ImageByteOrder
				? BitmapBitOrder
				? BitmapScanlineUnit
				? BitmapScanlinePad
				KeyCode MinKeycode;
				KeyCode MaxKeycode?
				Blob<4> _pad;
		*/
		class SetupResponse
		{
			friend class X11::Client;
			friend class X11::TrueServer;

			public:
				constexpr SetupResult GetResult() const;
				const std::string &GetReason() const;
			private:
				struct Data
				{
					SetupResult Result;
					std::string Reason;
					Version Version;
					uint16_t AdditionalWordCount;
				} mData;

				struct SuccessData
				{
					uint32_t ReleaseNumber;
					uint32_t ResourceIdBase;
					uint32_t ResourceIdMask;
					uint32_t MotionBufferSize;
					uint16_t VendorLength;
					// TODO: std::string Vendor;
					uint16_t MaxRequestWordCount;
					uint8_t RootsCount;
					// TODO: ? Roots
					uint8_t PixmapFormatsCount;
					// TODO: ? PixmapFormats
					// TODO: boost::endian::order ImageByteOrder;
					// TODO: BitEndian BitmapBitOrder
					// TODO: ? BitmapScanlineUnit
					// TODO: ? BitmapScanlinePad;
					// TODO: KeyCode MinKeyCode;
					// TODO: KeyCode MaxKeyCode;
				};

				std::optional<SuccessData> mSuccessData;
				LowProtocol::Blob<LowProtocol::ArbitrarySize> mExtra;

				void ReadSuccessData(LowProtocol::BlobReader &blobReader, size_t &dataLeft);
		};

		inline constexpr SetupResult SetupResponse::GetResult() const
		{
			return mData.Result;
		}

		inline const std::string &SetupResponse::GetReason() const
		{
			return mData.Reason;
		}
	}
}
}
}

#endif
