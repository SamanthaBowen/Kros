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

#ifndef Kros_Aux_X11_Protocol_SetupResponse_hpp
#define Kros_Aux_X11_Protocol_SetupResponse_hpp

#include <optional>
#include <string>
#include <vector>

#include <boost/endian/conversion.hpp>

#include "Kros/Aux/X11/KeyCode.hpp"
#include "Kros/Aux/X11/Screen.hpp"
#include "Kros/Aux/X11/Version.hpp"
#include "Kros/Aux/X11/detail/PixmapFormat.hpp"

#include "Kros/Aux/X11/LowProtocol/Blob.hpp"

namespace Kros
{
namespace Aux
{
namespace X11
{
	class Client;
	class Server;
	class TrueServer;

	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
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

		enum class BitEndian :
			uint8_t
		{
			LeastSignificantFirst	= 0,
			MostSignificantFirst	= 1,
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
			friend class X11::Server;
			friend class X11::TrueServer;

			public:
				constexpr SetupResult GetResult() const;
				const std::string &GetReason() const;
			private:
				struct Data
				{
					SetupResult Result;
					std::string Reason;
					Version2s Version;
					uint16_t AdditionalWordCount;
				} mData;

				struct SuccessData
				{
					uint32_t ReleaseNumber;
					uint32_t ResourceIdBase;
					uint32_t ResourceIdMask;
					uint32_t MotionBufferSize;
					std::string Vendor;
					uint16_t MaxRequestWordCount;
					std::vector<Screen*> Roots;
					std::vector<detail::PixmapFormat> PixmapFormats;
					boost::endian::order ImageByteOrder;
					BitEndian BitmapBitOrder;
					uint8_t BitmapScanlineUnitSize;
					uint8_t BitmapScanlinePad;
					KeyCode MinKeyCode;
					KeyCode MaxKeyCode;
					uint8_t Pad0[4];
					std::array<uint8_t, 4> Pad1;
				};

				std::optional<SuccessData> mSuccessData;
				LowProtocol::Blob<LowProtocol::ArbitrarySize> mExtra;

				void ReadSuccessData(Server &server, LowProtocol::BlobReader &reader);
				void WriteSuccessData(LowProtocol::BlobWriter &writer) const;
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
